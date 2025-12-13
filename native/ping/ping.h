#ifndef PING_H
#define PING_H

#include "../include/network_utils.h"
#include <winsock2.h>

#define IP_RECORD_ROUTE 0x7
#define MAX_IP_HDR_SIZE 60

// IP option header--use with socket option IP_OPTIONS
typedef struct _ipoptionhdr
{
    unsigned char code;    // Option type
    unsigned char len;     // Length of option hdr
    unsigned char ptr;     // Offset into options
    unsigned long addr[9]; // List of IP addrs
} IpOptionHeader;

typedef struct
{
    int success;     /* 1 = success, 0 = fail */
    int rtt;         /* Round-trip time in ms */
    int ttl;         /* Time to live */
    int bytes;       /* Bytes received */
    char ip[50];     /* IP address */
    char error[256]; /* Error message if failed */
} PingResult;

void DecodeIPOptions(char *buf, int bytes);
void DecodeICMPHeader(char *buf, int bytes, struct sockaddr_in *from, PingResult *results);

// // Ping function
int ping(const char *target, int count, int record_route, PingResult *results);
// int ping_silent(const char *target, int count, int record_route, PingResult *results);

#endif