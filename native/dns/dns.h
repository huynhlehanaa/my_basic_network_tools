#ifndef DNS_H
#define DNS_H

#include "../include/dns_utils.h"

#define MAX_DNS_ANSWERS 20

/* DNS Result structures */
typedef struct
{
    unsigned char *name;
    struct R_DATA *resource;
    unsigned char *rdata;
    int preference; // For MX records
} RES_RECORD;

/* DNS Answer Record */
typedef struct
{
    unsigned char name[256];
    int type;
    unsigned char value[256];
    int ttl;
} DNSAnswer;

/* DNS Query Result */
typedef struct
{
    int success;
    char hostname[256];
    int query_type;

    int answer_count;
    int auth_count;
    int additional_count;

    DNSAnswer answers[MAX_DNS_ANSWERS];
    DNSAnswer authorities[MAX_DNS_ANSWERS];
    DNSAnswer additional[MAX_DNS_ANSWERS];

    char error[256];
} DNSQueryResult;

// void ngethostbyname(unsigned char *host, int query_type);

// Main function - Returns result struct
int dns_query(unsigned char *host, int query_type, DNSQueryResult *result);

// int dns_lookup(const char *hostname, int query_type, DNSQueryResult *result);

#endif