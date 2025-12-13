#include "ping.h"

void DecodeIPOptions(char *buf, int bytes) // chuc nang la giai ma goi tin ICMP Echo Reply nhan duoc
{
    IpOptionHeader *ipopt = NULL;
    IN_ADDR inaddr;
    int i;
    HOSTENT *host = NULL;

    ipopt = (IpOptionHeader *)(buf + 20);

    // printf("RR:   ");
    for (i = 0; i < (ipopt->ptr / 4) - 1; i++)
    {
        inaddr.S_un.S_addr = ipopt->addr[i];
        host = gethostbyaddr((char *)&inaddr.S_un.S_addr,
                             sizeof(inaddr.S_un.S_addr), AF_INET);
    }
    return;
}

void DecodeICMPHeader(char *buf, int bytes,
                      struct sockaddr_in *from, PingResult *result) // chuc nang la hien thi thong tin Record Route neu co option -r
{
    IpHeader *iphdr = NULL;
    ICMPHeader *icmphdr = NULL;
    unsigned short iphdrlen;
    DWORD tick;
    static int icmpcount = 0;

    iphdr = (IpHeader *)buf;
    // Number of 32-bit words * 4 = bytes
    // iphdrlen = iphdr->h_len * 4;
    iphdrlen = IP_HLEN(iphdr->ver_ihl) * 4;
    tick = GetTickCount();

    if ((iphdrlen == MAX_IP_HDR_SIZE) && (!icmpcount))
        DecodeIPOptions(buf, bytes);

    if (bytes < iphdrlen + ICMP_MIN)
    {
        result->success = 0;
        // printf("Too few bytes from %s\n", inet_ntoa(from->sin_addr));
        return;
    }
    icmphdr = (ICMPHeader *)(buf + iphdrlen);

    if (icmphdr->i_type != ICMP_ECHOREPLY)
    {
        result->success = 0;
        // printf("nonecho type %d recvd\n", icmphdr->i_type);
        return;
    }

    // Make sure this is an ICMP reply to something we sent!
    //
    if (icmphdr->i_id != (USHORT)GetCurrentProcessId())
    {
        result->success = 0;
        // printf("someone else's packet!\n");
        return;
    }

    // Fill result
    result->success = 1;
    result->rtt = tick - icmphdr->timestamp;
    result->ttl = iphdr->ttl;
    result->bytes = bytes - iphdrlen;
    strcpy(result->ip, inet_ntoa(from->sin_addr));

    // printf("%d Reply from %s: bytes=%d time=%dms TTL=%d\n", icmphdr->i_seq, result->ip, result->bytes, result->rtt, result->ttl);
    // fflush(stdout);

    // icmpcount++;
    return;
}

int ping(const char *target, int count, int record_route, PingResult *results)
{
    WSADATA wsaData;
    SOCKET sockRaw = INVALID_SOCKET;
    struct sockaddr_in dest, from;
    int bread,
        fromlen = sizeof(from),
        timeout = 1000,
        ret,
        datasize,
        i;
    char *icmp_data = NULL,
         *recvbuf = NULL;
    unsigned int addr = 0;
    USHORT seq_no = 0;
    struct hostent *hp = NULL;
    IpOptionHeader ipopt;

    // Variables for statistics
    // int success_count = 0;
    // int min_rtt = 9999, max_rtt = 0, total_rtt = 0;

    // Local variables
    fromlen = sizeof(from);
    timeout = 1000;
    datasize = PACKET_SIZE + sizeof(ICMPHeader); // ICMPHeader
    seq_no = 0;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        // printf("WSAStartup() failed: %d\n", GetLastError());
        return -1;
    }

    //
    // WSA_FLAG_OVERLAPPED flag is required for SO_RCVTIMEO,
    // SO_SNDTIMEO option. If NULL is used as last param for
    // WSASocket, all I/O on the socket is synchronous, the
    // internal user mode wait code never gets a chance to
    // execute, and therefore kernel-mode I/O blocks forever.
    // A socket created via the socket function has the over-
    // lapped I/O attribute set internally. But here we need
    // to use WSASocket to specify a raw socket.
    //
    // If you want to use timeout with a synchronous
    // nonoverlapped socket created by WSASocket with last
    // param set to NULL, you can set the timeout by using
    // the select function, or you can use WSAEventSelect and
    // set the timeout in the WSAWaitForMultipleEvents
    // function.
    //
    sockRaw = WSASocket(AF_INET, SOCK_RAW, IPPROTO_ICMP, NULL, 0,
                        WSA_FLAG_OVERLAPPED); // tao raw socket
    if (sockRaw == INVALID_SOCKET)
    {
        // printf("WSASocket() failed: %d\n", WSAGetLastError());
        return -1;
    }
    if (record_route)
    {
        // Setup the IP option header to go out on every ICMP packet
        //
        ZeroMemory(&ipopt, sizeof(ipopt));
        ipopt.code = IP_RECORD_ROUTE; // Record route option
        ipopt.ptr = 4;                // Point to the first addr offset
        ipopt.len = 39;               // Length of option header
        setsockopt(sockRaw, IPPROTO_IP, IP_OPTIONS,
                   (char *)&ipopt, sizeof(ipopt));
        // ret = setsockopt(sockRaw, IPPROTO_IP, IP_OPTIONS,
        //                  (char *)&ipopt, sizeof(ipopt));
        // if (ret == SOCKET_ERROR)
        // {
        //     printf("setsockopt(IP_OPTIONS) failed: %d\n",
        //            WSAGetLastError());
        // }
    }
    // Set the send/recv timeout values
    //
    setsockopt(sockRaw, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
    setsockopt(sockRaw, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));

    memset(&dest, 0, sizeof(dest));
    //
    // Resolve the endpoint's name if necessary
    //
    dest.sin_family = AF_INET;
    if ((dest.sin_addr.s_addr = inet_addr(target)) == INADDR_NONE) // resolve hostname
    {
        if ((hp = gethostbyname(target)) != NULL) // chuyen domain thanh IP
        {
            memcpy(&(dest.sin_addr), hp->h_addr, hp->h_length);
            dest.sin_family = hp->h_addrtype;
            // printf("dest.sin_addr = %s\n", inet_ntoa(dest.sin_addr));
        }
        else
        {
            // printf("gethostbyname() failed: %d\n",
            //    WSAGetLastError());
            return -1;
        }
    }

    icmp_data = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY,
                          MAX_PACKET);
    recvbuf = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY,
                        MAX_PACKET);
    if (!icmp_data || !recvbuf)
    {
        if (icmp_data)
            HeapFree(GetProcessHeap(), 0, icmp_data);
        if (recvbuf)
            HeapFree(GetProcessHeap(), 0, recvbuf);
        closesocket(sockRaw);
        WSACleanup();
        return -1;
    }

    FillICMPData(icmp_data, datasize);
    //
    // Start sending/receiving ICMP packets
    //
    /* ============ PING LOOP ============ */
    // printf("\nPinging %s [%s] with %d bytes of data:\n",
    //        target, inet_ntoa(dest.sin_addr), PACKET_SIZE);
    // fflush(stdout);

    for (i = 0; i < count; i++)
    {
        // Reset result
        memset(&results[i], 0, sizeof(PingResult));

        // Prepare packet
        ((ICMPHeader *)icmp_data)->i_cksum = 0;
        ((ICMPHeader *)icmp_data)->timestamp = GetTickCount();
        ((ICMPHeader *)icmp_data)->i_seq = seq_no++;
        ((ICMPHeader *)icmp_data)->i_cksum = checksum((USHORT *)icmp_data, datasize);

        // Send
        bread = sendto(sockRaw, icmp_data, datasize, 0, (struct sockaddr *)&dest, sizeof(dest));
        if (bread == SOCKET_ERROR)
        {
            // if (WSAGetLastError() == WSAETIMEDOUT)
            // {
            //     printf("  Request timed out.\n");
            //     strcpy(results[i].error, "Timeout");
            // }
            // else
            // {
            //     sprintf(results[i].error, "sendto failed: %d", WSAGetLastError());
            //     printf("  %s\n", results[i].error);
            // }
            results[i].success = 0;
            strcpy(results[i].error, "Timeout");
            Sleep(1000);
            continue;
        }

        // Receive
        bread = recvfrom(sockRaw, recvbuf, MAX_PACKET, 0, (struct sockaddr *)&from, &fromlen);
        if (bread == SOCKET_ERROR)
        {
            // if (WSAGetLastError() == WSAETIMEDOUT)
            // {
            //     printf("  Request timed out.\n");
            //     strcpy(results[i].error, "Timeout");
            // }
            // else
            // {
            //     sprintf(results[i].error, "recvfrom failed: %d", WSAGetLastError());
            //     printf("  %s\n", results[i].error);
            // }
            results[i].success = 0;
            strcpy(results[i].error, "Timeout");
            Sleep(1000);
            continue;
        }

        // Decode
        DecodeICMPHeader(recvbuf, bread, &from, &results[i]);

        // if (results[i].success)
        // {
        //     success_count++;
        //     total_rtt += results[i].rtt;
        //     if (results[i].rtt < min_rtt)
        //         min_rtt = results[i].rtt;
        //     if (results[i].rtt > max_rtt)
        //         max_rtt = results[i].rtt;
        // }
        // Sleep(1000);
    }

    /* ============ PRINT STATISTICS ============ */
    // printf("\n");
    // fflush(stdout);
    // printf("----------------------------------------\n");
    // fflush(stdout);
    // printf("Ping statistics for %s:\n", inet_ntoa(dest.sin_addr));
    // fflush(stdout);
    // printf("    Packets: Sent = %d, Received = %d, Lost = %d",
    //        count, success_count, count - success_count);
    // fflush(stdout);

    // if (count > 0)
    // {
    //     printf(" (%. 0f%% loss)\n", (count - success_count) * 100.0 / count);
    // }
    // else
    // {
    //     printf("\n");
    // }
    // fflush(stdout);

    // if (success_count > 0)
    // {
    //     printf("Approximate round trip times in milli-seconds:\n");
    //     printf("    Minimum = %dms, Maximum = %dms, Average = %dms\n",
    //            min_rtt, max_rtt, total_rtt / success_count);
    // }

    // printf("\n");
    // fflush(stdout);

    // Cleanup
    //
    if (sockRaw != INVALID_SOCKET)
        closesocket(sockRaw);
    HeapFree(GetProcessHeap(), 0, recvbuf);
    HeapFree(GetProcessHeap(), 0, icmp_data);

    WSACleanup();
    return 0;
}