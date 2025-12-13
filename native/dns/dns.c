#include "dns.h"

extern char dns_servers[10][100];

int dns_query(unsigned char *host, int query_type, DNSQueryResult *result)
{
    unsigned char buf[65536], *qname, *reader;
    int i, j, stop;
    SOCKET s;
    struct sockaddr_in a, dest;
    struct DNS_HEADER *dns = NULL;
    struct QUESTION *qinfo = NULL;
    int dns_timeout = 1500;

    RES_RECORD answers[20];

    static int winsock_initialized = 0;
    static WSADATA wsaData;

    if (!winsock_initialized)
    {
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
        {
            strcpy(result->error, "WSAStartup failed");
            return -1;
        }
        winsock_initialized = 1;
    }

    static int dns_initialized = 0;
    if (!dns_initialized)
    {
        RetrieveDnsServersFromRegistry();
        dns_initialized = 1;
    }

    // Init result
    memset(result, 0, sizeof(DNSQueryResult));
    strcpy(result->hostname, (char *)host);
    result->query_type = query_type;

    // Create socket
    s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s == INVALID_SOCKET)
    {
        strcpy(result->error, "Failed to create socket");
        return -1;
    }

    // Configure DNS server
    dest.sin_family = AF_INET;
    dest.sin_port = htons(53);

    if (strlen(dns_servers[0]) > 0)
    {
        dest.sin_addr.s_addr = inet_addr(dns_servers[0]);
    }
    else
    {
        dest.sin_addr.s_addr = inet_addr("8.8.8.8");
    }

    // Prepare DNS packet
    memset(buf, 0, sizeof(buf));
    dns = (struct DNS_HEADER *)&buf;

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

    // Add hostname
    qname = (unsigned char *)&buf[sizeof(struct DNS_HEADER)];
    ChangetoDnsNameFormat(qname, host);

    qinfo = (struct QUESTION *)&buf[sizeof(struct DNS_HEADER) + (strlen((const char *)qname) + 1)];
    qinfo->qtype = htons(query_type);
    qinfo->qclass = htons(1);

    // Send query
    if (sendto(s, (char *)buf, sizeof(struct DNS_HEADER) + (strlen((const char *)qname) + 1) + sizeof(struct QUESTION), 0, (struct sockaddr *)&dest, sizeof(dest)) == SOCKET_ERROR)
    {
        sprintf(result->error, "Send failed: %d", WSAGetLastError());
        closesocket(s);
        return -1;
    }

    // Receive response
    i = sizeof(dest);
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (char *)&dns_timeout, sizeof(dns_timeout));

    if (recvfrom(s, (char *)buf, 65536, 0, (struct sockaddr *)&dest, &i) == SOCKET_ERROR)
    {
        sprintf(result->error, "Receive failed: %d", WSAGetLastError());
        closesocket(s);
        return -1;
    }

    dns = (struct DNS_HEADER *)buf;
    reader = &buf[sizeof(struct DNS_HEADER) + (strlen((const char *)qname) + 1) + sizeof(struct QUESTION)];

    result->answer_count = ntohs(dns->ans_count);
    result->auth_count = ntohs(dns->auth_count);
    result->additional_count = ntohs(dns->add_count);

    // Read answers - KHÔNG PRINTF
    stop = 0;
    for (i = 0; i < result->answer_count && i < 20; i++)
    {
        answers[i].name = ReadName(reader, buf, &stop);
        reader = reader + stop;

        answers[i].resource = (struct R_DATA *)(reader);
        reader = reader + sizeof(struct R_DATA);

        if (ntohs(answers[i].resource->type) == T_A)
        {
            answers[i].rdata = (unsigned char *)malloc(ntohs(answers[i].resource->data_len) + 1);
            for (j = 0; j < ntohs(answers[i].resource->data_len); j++)
                answers[i].rdata[j] = reader[j];
            answers[i].rdata[ntohs(answers[i].resource->data_len)] = '\0';
            reader = reader + ntohs(answers[i].resource->data_len);
        }
        else if (ntohs(answers[i].resource->type) == T_MX)
        {
            // READ MX PREFERENCE
            uint16_t preference = ntohs(*(uint16_t *)reader);
            reader += 2;

            answers[i].preference = preference;

            // READ EXCHANGE DOMAIN
            answers[i].rdata = ReadName(reader, buf, &stop);
            reader += stop;
        }
        else
        {
            answers[i].rdata = ReadName(reader, buf, &stop);
            reader = reader + stop;
        }
    }

    // COPY TO RESULT STRUCT
    for (i = 0; i < result->answer_count && i < MAX_DNS_ANSWERS; i++)
    {
        int rtype = ntohs(answers[i].resource->type);

        strcpy((char *)result->answers[i].name, (char *)answers[i].name);
        result->answers[i].type = rtype;
        result->answers[i].ttl = ntohl(answers[i].resource->ttl);

        if (rtype == T_A)
        {
            long *p = (long *)answers[i].rdata;
            a.sin_addr.s_addr = (*p);
            strcpy((char *)result->answers[i].value, inet_ntoa(a.sin_addr));
        }
        else if (rtype == T_CNAME || rtype == T_NS || rtype == T_PTR || rtype == T_SOA)
        {
            strcpy((char *)result->answers[i].value, (char *)answers[i].rdata);
        }
        else if (rtype == T_MX)
        {
            sprintf((char *)result->answers[i].value, "%d %s",
                    answers[i].preference,
                    answers[i].rdata);
        }
        else
        {
            strcpy((char *)result->answers[i].value, (char *)answers[i].rdata);
        }
    }

    // Cleanup
    for (i = 0; i < result->answer_count && i < 20; i++)
    {
        free(answers[i].name);
        if (ntohs(answers[i].resource->type) == T_A)
        {
            free(answers[i].rdata);
        }
        else
        {
            free(answers[i].rdata);
        }
    }

    closesocket(s);
    result->success = 1;
    return 0;
}