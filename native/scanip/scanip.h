#ifndef SCANIP_H
#define SCANIP_H

#include "../include/network_utils.h"
#include <winsock2.h>

#define PING_TIMEOUT 3000
#define BATCH_SIZE 25
#define MAX_HOSTS 256

/* Host Result */
typedef struct
{
    char ip[50];
    int active; /* 1 = active, 0 = inactive */
    int rtt;    /* Round-trip time */
    int ttl;    /* Time to live */
} HostResult;

/* Scan Result */
typedef struct
{
    char network[50];            /* Network address */
    char subnet[50];             /* Subnet mask */
    char broadcast[50];          /* Broadcast address */
    unsigned long total_hosts;   /* Total hosts to scan */
    int active_count;            /* Active hosts found */
    HostResult hosts[MAX_HOSTS]; /* Results for each host */
} ScanResult;

int GetLocalIPFromRegistry(char *ip_out, char *subnet_out, char *gateway_out, char *adapter_name_out);
// void CalculateNetworkRange(unsigned long ip, unsigned long subnet,
//                            unsigned long *network_out,
//                            unsigned long *broadcast_out,
//                            unsigned long *host_count_out);

int ScanNetwork(unsigned long network, unsigned long broadcast, unsigned long total_hosts, ScanResult *result);

#endif