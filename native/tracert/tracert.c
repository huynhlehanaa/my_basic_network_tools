#include "tracert.h"

extern char dns_servers[10][100];

int ManualDNSQuery(unsigned char *query_name, int query_type, char *result)
{
    unsigned char buf[65536], *qname, *reader;
    int i, stop, packet_size, dns_timeout;
    SOCKET s;
    struct sockaddr_in dest;
    struct DNS_HEADER *dns;
    struct QUESTION *qinfo;
    unsigned char *answer_name, *answer_rdata, hostcpy[256];
    struct R_DATA *answer_resource;

    s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s == INVALID_SOCKET)
        return -1;

    dest.sin_family = AF_INET;
    dest.sin_port = htons(53);
    dest.sin_addr.s_addr = inet_addr(strlen(dns_servers[0]) > 0 ? dns_servers[0] : "8.8.8.8");

    memset(buf, 0, sizeof(buf));
    dns = (struct DNS_HEADER *)buf;

    dns->id = (unsigned short)htons(GetCurrentProcessId());
    dns->qr = 0;
    dns->opcode = 0;
    dns->aa = 0;
    dns->tc = 0;
    dns->rd = 1;
    dns->ra = 0;
    dns->z = 0;
    dns->ad = 0;
    dns->cd = 0;
    dns->rcode = 0;
    dns->q_count = htons(1);
    dns->ans_count = 0;
    dns->auth_count = 0;
    dns->add_count = 0;

    qname = (unsigned char *)&buf[sizeof(struct DNS_HEADER)];
    strcpy((char *)hostcpy, (char *)query_name);
    ChangetoDnsNameFormat(qname, hostcpy);

    qinfo = (struct QUESTION *)&buf[sizeof(struct DNS_HEADER) + strlen((const char *)qname) + 1];
    qinfo->qtype = htons(query_type);
    qinfo->qclass = htons(1);

    packet_size = sizeof(struct DNS_HEADER) + strlen((const char *)qname) + 1 + sizeof(struct QUESTION);

    if (sendto(s, (char *)buf, packet_size, 0, (struct sockaddr *)&dest, sizeof(dest)) == SOCKET_ERROR)
    {
        closesocket(s);
        return -1;
    }

    i = sizeof(dest);
    dns_timeout = 2000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (char *)&dns_timeout, sizeof(dns_timeout));

    if (recvfrom(s, (char *)buf, 65536, 0, (struct sockaddr *)&dest, &i) == SOCKET_ERROR)
    {
        closesocket(s);
        return -1;
    }

    dns = (struct DNS_HEADER *)buf;

    if (ntohs(dns->ans_count) == 0)
    {
        closesocket(s);
        return -1;
    }

    reader = &buf[sizeof(struct DNS_HEADER) + strlen((const char *)qname) + 1 + sizeof(struct QUESTION)];

    answer_name = ReadName(reader, buf, &stop);
    reader += stop;

    answer_resource = (struct R_DATA *)reader;
    reader += sizeof(struct R_DATA);

    if (ntohs(answer_resource->type) == T_A)
    {
        struct sockaddr_in a;
        long *p;

        answer_rdata = (unsigned char *)malloc(ntohs(answer_resource->data_len));
        for (i = 0; i < ntohs(answer_resource->data_len); i++)
            answer_rdata[i] = reader[i];

        p = (long *)answer_rdata;
        a.sin_addr.s_addr = *p;
        strcpy(result, inet_ntoa(a.sin_addr));

        free(answer_rdata);
    }
    else if (ntohs(answer_resource->type) == T_PTR)
    {
        answer_rdata = ReadName(reader, buf, &stop);
        strcpy(result, (char *)answer_rdata);
        free(answer_rdata);
    }
    else
    {
        free(answer_name);
        closesocket(s);
        return -1;
    }

    free(answer_name);
    closesocket(s);
    return 0;
}

int ManualForwardDNS(char *hostname, char *ip_out)
{
    unsigned char query[256];
    unsigned long addr;

    addr = inet_addr(hostname);
    if (addr != INADDR_NONE)
    {
        strcpy(ip_out, hostname);
        return 0;
    }

    strcpy((char *)query, hostname);
    return ManualDNSQuery(query, T_A, ip_out);
}

int ManualReverseDNS(char *ip, char *hostname_out)
{
    unsigned char query[256];
    int a, b, c, d;

    if (sscanf(ip, "%d.%d.%d.%d", &a, &b, &c, &d) != 4)
        return -1;

    sprintf((char *)query, "%d.%d.%d.%d.in-addr.arpa", d, c, b, a);
    return ManualDNSQuery(query, T_PTR, hostname_out);
}

int traceroute(const char *target, TracerouteResult *result)
{
    SOCKET sock;
    struct sockaddr_in dest, reply_addr;
    int timeout, ttl, probe, ret, addrlen, got_reply;
    char sendbuf[PACKET_SIZE], recvbuf[1024];
    USHORT pid;
    DWORD start, rtt;
    IpHeader *ip;
    ICMPHeader *pIcmp, *rcvIcmp;
    int iphdr_len;

    // Init result
    memset(result, 0, sizeof(TracerouteResult));
    strcpy(result->target, target);

    // Resolve target
    // printf("\nResolving %s...  ", target);
    // fflush(stdout);

    if (ManualForwardDNS((char *)target, result->target_ip) != 0)
    {
        sprintf(result->error, "DNS resolution failed");
        // printf("Failed!\n");
        return -1;
    }
    // printf("%s\n", result->target_ip);
    // fflush(stdout);

    // Create socket
    sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sock == INVALID_SOCKET)
    {
        sprintf(result->error, "Failed to create socket!");
        return -1;
    }

    timeout = TIMEOUT;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));

    memset(&dest, 0, sizeof(dest));
    dest.sin_family = AF_INET;
    dest.sin_addr.s_addr = inet_addr(result->target_ip);

    // printf("\nTracing route to %s [%s]\n", target, result->target_ip);
    // printf("over a maximum of %d hops:\n\n", MAX_HOPS);
    // fflush(stdout);

    pid = (USHORT)GetCurrentProcessId();

    // Traceroute loop
    for (ttl = 1; ttl <= MAX_HOPS; ttl++)
    {
        setsockopt(sock, IPPROTO_IP, IP_TTL, (char *)&ttl, sizeof(ttl));
        // printf("%3d    ", ttl);
        // fflush(stdout);

        result->hops[ttl - 1].hop_number = ttl;
        got_reply = 0;

        /* 3 probes */
        for (probe = 0; probe < 3; probe++)
        {
            pIcmp = (ICMPHeader *)sendbuf;
            pIcmp->i_type = ICMP_ECHO;
            pIcmp->i_code = 0;
            pIcmp->i_cksum = 0;
            pIcmp->i_id = pid;
            pIcmp->i_seq = ttl;

            memset(sendbuf + sizeof(ICMPHeader), 0, PACKET_SIZE - sizeof(ICMPHeader));
            pIcmp->i_cksum = checksum((USHORT *)sendbuf, PACKET_SIZE);

            start = GetTickCount();
            sendto(sock, sendbuf, PACKET_SIZE, 0, (struct sockaddr *)&dest, sizeof(dest));

            addrlen = sizeof(reply_addr);
            ret = recvfrom(sock, recvbuf, sizeof(recvbuf), 0, (struct sockaddr *)&reply_addr, &addrlen);
            rtt = GetTickCount() - start;

            if (ret == SOCKET_ERROR)
            {
                // printf(" *      ");
                result->hops[ttl - 1].rtt[probe] = -1;
            }
            else
            {
                ip = (IpHeader *)recvbuf;
                iphdr_len = IP_HLEN(ip->ver_ihl) * 4;
                rcvIcmp = (ICMPHeader *)(recvbuf + iphdr_len);

                if (rcvIcmp->i_type == ICMP_TIME_EXCEEDED ||
                    (rcvIcmp->i_type == ICMP_ECHOREPLY && rcvIcmp->i_id == pid))
                {
                    // if (rtt < 1)
                    //     printf("<1ms    ");
                    // else
                    //     printf("%lums    ", rtt);

                    result->hops[ttl - 1].rtt[probe] = (int)rtt;
                    got_reply = 1;

                    if (probe == 0) /* First probe */
                    {
                        strcpy(result->hops[ttl - 1].ip, inet_ntoa(reply_addr.sin_addr));
                    }
                }
                else
                {
                    // printf(" *      ");
                    result->hops[ttl - 1].rtt[probe] = -1;
                }
            }
            fflush(stdout);
        }

        // Reverse DNS lookup
        if (got_reply)
        {
            result->hops[ttl - 1].success = 1;
            ManualReverseDNS(result->hops[ttl - 1].ip, result->hops[ttl - 1].hostname);

            // if (ManualReverseDNS(result->hops[ttl - 1].ip, result->hops[ttl - 1].hostname) == 0 &&
            //     strlen(result->hops[ttl - 1].hostname) > 0)
            // {
            //     printf("  %s [%s]", result->hops[ttl - 1].hostname, result->hops[ttl - 1].ip);
            // }
            // else
            // {
            //     printf("  %s", result->hops[ttl - 1].ip);
            // }
        }
        // printf("\n");
        // fflush(stdout);

        // Check if reached destination
        if (got_reply && ret != SOCKET_ERROR)
        {
            ip = (IpHeader *)recvbuf;
            iphdr_len = IP_HLEN(ip->ver_ihl) * 4;
            rcvIcmp = (ICMPHeader *)(recvbuf + iphdr_len);

            if (rcvIcmp->i_type == ICMP_ECHOREPLY && rcvIcmp->i_id == pid)
            {
                // printf("\nTrace complete.\n\n");
                // fflush(stdout);
                result->reached = 1;
                result->total_hops = ttl;
                closesocket(sock);
                return 0;
            }
        }
    }

    if (!result->reached)
    {
        result->total_hops = MAX_HOPS;
        // printf("\nMax hops reached. Trace incomplete.\n\n");
        // fflush(stdout);
    }

    closesocket(sock);
    return 0;
}