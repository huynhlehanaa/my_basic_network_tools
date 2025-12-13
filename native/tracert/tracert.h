#ifndef TRACERT_H
#define TRACERT_H

#include "../include/network_utils.h"
#include "../include/dns_utils.h"

#define ICMP_TIME_EXCEEDED 11
#define MAX_HOPS 30
#define TIMEOUT 3000

/* Hop Result */
typedef struct
{
    int hop_number;
    int success;        /* 1 = got reply, 0 = timeout */
    int rtt[3];         /* RTT for 3 probes (ms) */
    char ip[50];        /* IP address */
    char hostname[256]; /* Reverse DNS hostname */
} HopResult;

/* Traceroute Result */
typedef struct
{
    char target[256];   /* Target hostname/IP */
    char target_ip[50]; /* Resolved target IP */
    int total_hops;     /* Number of hops traced */
    int reached;        /* 1 = reached destination, 0 = max hops */
    HopResult hops[MAX_HOPS];
    char error[256];
} TracerouteResult;

/* ============ DNS HELPER FUNCTIONS ============ */
int ManualDNSQuery(unsigned char *query_name, int query_type, char *result);
int ManualForwardDNS(char *hostname, char *ip_out);
int ManualReverseDNS(char *ip, char *hostname_out);

// /* ============ MAIN TRACEROUTE FUNCTION ============ */
int traceroute(const char *target, TracerouteResult *result);
#endif