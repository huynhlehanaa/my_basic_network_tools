#include "scanip.h"

int GetLocalIPFromRegistry(char *ip_out, char *subnet_out, char *gateway_out, char *adapter_name_out)
{
    HKEY hkey = 0, hkey_conn = 0;
    char name[256];
    char *path = "SYSTEM\\CurrentControlSet\\Services\\Tcpip\\Parameters\\Interfaces";
    char fullpath[512], conn_path[512];
    unsigned long s;
    int i, err;
    HKEY inter;
    unsigned long count;
    char dhcp_ip[256], static_ip[256];
    char dhcp_subnet[256], static_subnet[256];
    char gateway_tmp[256], adapter_tmp[256];

    if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, path, 0, KEY_READ, &hkey) != ERROR_SUCCESS)
    {
        return -1;
    }

    RegQueryInfoKey(hkey, 0, 0, 0, &count, 0, 0, 0, 0, 0, 0, 0);

    for (i = 0; i < (int)count; i++)
    {
        s = 256;
        if (RegEnumKeyEx(hkey, i, name, &s, 0, 0, 0, 0) != ERROR_SUCCESS)
            continue;

        strcpy(fullpath, path);
        strcat(fullpath, "\\");
        strcat(fullpath, name);

        if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, fullpath, 0, KEY_READ, &inter) != ERROR_SUCCESS)
            continue;

        // Read adapter name
        adapter_tmp[0] = '\0';
        sprintf(conn_path, "SYSTEM\\CurrentControlSet\\Control\\Network\\{4D36E972-E325-11CE-BFC1-08002BE10318}\\%s\\Connection", name);
        if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, conn_path, 0, KEY_READ, &hkey_conn) == ERROR_SUCCESS)
        {
            s = 256;
            RegQueryValueEx(hkey_conn, "Name", 0, 0, (unsigned char *)adapter_tmp, &s);
            RegCloseKey(hkey_conn);
        }

        // Only process Wi-Fi adapter
        if (strlen(adapter_tmp) == 0 || strcmp(adapter_tmp, "Wi-Fi") != 0)
        {
            RegCloseKey(inter);
            continue;
        }

        // Check gateway
        s = 256;
        int has_gateway = 0;

        if (RegQueryValueEx(inter, "DhcpDefaultGateway", 0, 0, (unsigned char *)gateway_tmp, &s) == ERROR_SUCCESS &&
            strlen(gateway_tmp) > 0 && strcmp(gateway_tmp, "0.0.0.0") != 0)
            has_gateway = 1;

        if (!has_gateway)
        {
            s = 256;
            if (RegQueryValueEx(inter, "DefaultGateway", 0, 0, (unsigned char *)gateway_tmp, &s) == ERROR_SUCCESS &&
                strlen(gateway_tmp) > 0 && strcmp(gateway_tmp, "0.0.0.0") != 0)
                has_gateway = 1;
        }

        if (!has_gateway)
        {
            RegCloseKey(inter);
            continue;
        }

        // Try DHCP IP
        s = 256;
        err = RegQueryValueEx(inter, "DhcpIPAddress", 0, 0, (unsigned char *)dhcp_ip, &s);
        if (err == ERROR_SUCCESS && strlen(dhcp_ip) > 0 && strcmp(dhcp_ip, "0.0.0.0") != 0)
        {
            s = 256;
            RegQueryValueEx(inter, "DhcpSubnetMask", 0, 0, (unsigned char *)dhcp_subnet, &s);

            if (strlen(dhcp_subnet) > 0)
            {
                strcpy(ip_out, dhcp_ip);
                strcpy(subnet_out, dhcp_subnet);
                strcpy(gateway_out, gateway_tmp);
                strcpy(adapter_name_out, adapter_tmp);

                RegCloseKey(inter);
                RegCloseKey(hkey);
                return 0;
            }
        }

        // Try static IP
        s = 256;
        err = RegQueryValueEx(inter, "IPAddress", 0, 0, (unsigned char *)static_ip, &s);
        if (err == ERROR_SUCCESS && strlen(static_ip) > 0 && strcmp(static_ip, "0. 0.0.0") != 0)
        {
            s = 256;
            RegQueryValueEx(inter, "SubnetMask", 0, 0, (unsigned char *)static_subnet, &s);

            if (strlen(static_subnet) > 0)
            {
                strcpy(ip_out, static_ip);
                strcpy(subnet_out, static_subnet);
                strcpy(gateway_out, gateway_tmp);
                strcpy(adapter_name_out, adapter_tmp);

                RegCloseKey(inter);
                RegCloseKey(hkey);
                return 0;
            }
        }

        RegCloseKey(inter);
    }

    RegCloseKey(hkey);
    return -1;
}

// CALCULATE NETWORK RANGE
// void CalculateNetworkRange(unsigned long ip, unsigned long subnet,
//                            unsigned long *network_out, unsigned long *broadcast_out,
//                            unsigned long *host_count_out)
// {
//     struct in_addr addr;
//     unsigned long host_bits;

//     *network_out = ip & subnet;
//     *broadcast_out = *network_out | (~subnet);

//     host_bits = ~subnet;
//     *host_count_out = ntohl(host_bits) - 1;

//     printf("\nNetwork Information:\n");

//     addr.s_addr = *network_out;
//     printf("    Network Address:   %s\n", inet_ntoa(addr));

//     addr.s_addr = *broadcast_out;
//     printf("    Broadcast Address: %s\n", inet_ntoa(addr));

//     printf("    Usable Hosts:      %lu\n", *host_count_out);
// }

// SCAN NETWORK
int ScanNetwork(unsigned long network, unsigned long broadcast, unsigned long total_hosts, ScanResult *result)
{
    SOCKET sock;
    unsigned long current_ip;
    int scanned_count;
    struct sockaddr_in dest, from;
    char *icmp_data, *recvbuf;
    int datasize;
    DWORD start_tick;
    int batch_count;
    unsigned long batch_ips[BATCH_SIZE];
    DWORD batch_times[BATCH_SIZE];
    USHORT batch_seqs[BATCH_SIZE];
    u_long mode;
    int i, j, fromlen, ret;
    IpHeader *iphdr;
    ICMPHeader *icmphdr;
    unsigned short iphdrlen;
    USHORT seq;
    struct in_addr addr;

    /* Init result */
    memset(result, 0, sizeof(ScanResult));
    addr.s_addr = network;
    strcpy(result->network, inet_ntoa(addr));
    addr.s_addr = broadcast;
    strcpy(result->broadcast, inet_ntoa(addr));
    result->total_hosts = total_hosts;
    result->active_count = 0;

    scanned_count = 0;
    batch_count = 0;
    datasize = PACKET_SIZE + sizeof(ICMPHeader);
    seq = 0;

    // Create socket
    sock = WSASocket(AF_INET, SOCK_RAW, IPPROTO_ICMP, NULL, 0, WSA_FLAG_OVERLAPPED);
    if (sock == INVALID_SOCKET)
    {
        // printf("\nFailed to create raw socket.\n");
        return -1;
    }

    // Set non-blocking
    mode = 1;
    ioctlsocket(sock, FIONBIO, &mode);

    // Allocate buffers
    icmp_data = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, MAX_PACKET);
    recvbuf = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, MAX_PACKET);
    if (!icmp_data || !recvbuf)
    {
        if (icmp_data)
            HeapFree(GetProcessHeap(), 0, icmp_data);
        if (recvbuf)
            HeapFree(GetProcessHeap(), 0, recvbuf);
        closesocket(sock);
        return -1;
    }

    // printf("\nStarting network scan (batch: %d)...\n", BATCH_SIZE);

    // Scan loop
    for (current_ip = ntohl(network) + 1; current_ip < ntohl(broadcast); current_ip++)
    {
        batch_ips[batch_count] = htonl(current_ip);
        batch_seqs[batch_count] = seq++;
        batch_count++;
        scanned_count++;

        if (batch_count == BATCH_SIZE || current_ip == ntohl(broadcast) - 1)
        {
            // Send batch
            for (i = 0; i < batch_count; i++)
            {
                memset(icmp_data, 0, MAX_PACKET);
                FillICMPData(icmp_data, datasize);

                ((ICMPHeader *)icmp_data)->i_seq = batch_seqs[i];
                ((ICMPHeader *)icmp_data)->timestamp = GetTickCount();
                ((ICMPHeader *)icmp_data)->i_cksum = 0;
                ((ICMPHeader *)icmp_data)->i_cksum = checksum((USHORT *)icmp_data, datasize);

                batch_times[i] = ((ICMPHeader *)icmp_data)->timestamp;

                memset(&dest, 0, sizeof(dest));
                dest.sin_family = AF_INET;
                dest.sin_addr.s_addr = batch_ips[i];

                sendto(sock, icmp_data, datasize, 0, (struct sockaddr *)&dest, sizeof(dest));
            }

            // Receive replies
            start_tick = GetTickCount();
            while (GetTickCount() - start_tick < PING_TIMEOUT)
            {
                fromlen = sizeof(from);
                ret = recvfrom(sock, recvbuf, MAX_PACKET, 0, (struct sockaddr *)&from, &fromlen);

                if (ret > 0)
                {
                    iphdr = (IpHeader *)recvbuf;
                    iphdrlen = IP_HLEN(iphdr->ver_ihl) * 4;

                    if (ret < iphdrlen + ICMP_MIN)
                        continue;

                    icmphdr = (ICMPHeader *)(recvbuf + iphdrlen);

                    if (icmphdr->i_type != ICMP_ECHOREPLY ||
                        icmphdr->i_id != (USHORT)GetCurrentProcessId())
                        continue;

                    // Find IP in batch
                    for (j = 0; j < batch_count; j++)
                    {
                        if (batch_seqs[j] == icmphdr->i_seq &&
                            batch_ips[j] == from.sin_addr.s_addr)
                        {
                            if (result->active_count < MAX_HOSTS)
                            {
                                strcpy(result->hosts[result->active_count].ip, inet_ntoa(from.sin_addr));
                                result->hosts[result->active_count].active = 1;
                                result->hosts[result->active_count].rtt = GetTickCount() - batch_times[j];
                                result->hosts[result->active_count].ttl = iphdr->ttl;

                                result->active_count++;
                            }

                            batch_seqs[j] = 0xFFFF;
                            break;
                        }
                    }
                }
                else
                {
                    Sleep(1);
                }
            }

            batch_count = 0;

            // printf("\rProgress: %d/%lu hosts scanned (%d active)    ",
            //        scanned_count, total_hosts, result->active_count);
            // fflush(stdout);
        }
    }

    // printf("\n------------------------------------------------------------\n");
    // printf("Scan Summary:\n");
    // printf("    Total Scanned: %d hosts\n", scanned_count);
    // printf("    Active:        %d hosts\n", result->active_count);
    // printf("    Inactive:      %d hosts\n", scanned_count - result->active_count);
    // fflush(stdout);

    // printf("%-18s %-12s %s\n", "IP Address", "Status", "Details");
    // printf("------------------------------------------------------------\n");
    // fflush(stdout);

    // if (result->active_count > 0)
    // {
    //     for (i = 0; i < result->active_count; i++)
    //     {
    //         printf("%-18s %-12s (RTT: %3dms, TTL: %3d)\n",
    //                result->hosts[i].ip,
    //                "ACTIVE",
    //                result->hosts[i].rtt,
    //                result->hosts[i].ttl);
    //     }
    // }
    // fflush(stdout);

    // Cleanup
    HeapFree(GetProcessHeap(), 0, icmp_data);
    HeapFree(GetProcessHeap(), 0, recvbuf);
    closesocket(sock);

    return 0;
}