#ifndef DNS_UTILS_H
#define DNS_UTILS_H

#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "advapi32.lib")

/* DNS Query Types */
#define T_A 1     /* IPv4 address */
#define T_NS 2    /* Name Server */
#define T_CNAME 5 /* Canonical name (alias) */
#define T_SOA 6   /* Start of authority */
#define T_PTR 12  /* Domain name pointer (reverse DNS) */
#define T_MX 15   /* Mail exchange */

// DNS header structure
struct DNS_HEADER
{
    unsigned short id; // ID de ghep cap request/ response

    unsigned char rd : 1;     // recursion desired (yeu cau de quy)
    unsigned char tc : 1;     // truncated message (bi cat ngan)
    unsigned char aa : 1;     // authoritive answer (tra loi chinh thuc)
    unsigned char opcode : 4; // loai truy van (0=standard query)
    unsigned char qr : 1;     // query/response flag (0=query, 1=response)

    unsigned char rcode : 4; // response code (0=no error)
    unsigned char cd : 1;    // checking disabled
    unsigned char ad : 1;    // authenticated data
    unsigned char z : 1;     // its z! reserved
    unsigned char ra : 1;    // recursion available

    unsigned short q_count;    // number of question entries (so luong cau hoi)
    unsigned short ans_count;  // number of answer entries (so luong cau tra loi)
    unsigned short auth_count; // number of authority entries
    unsigned short add_count;  // number of resource entries
};

// Constant sized fields of query structure
struct QUESTION
{
    unsigned short qtype;
    unsigned short qclass;
};

// Constant sized fields of the resource record structure
#pragma pack(push, 1)
struct R_DATA
{
    unsigned short type; // Loai record
    unsigned short _class;
    unsigned int ttl;
    unsigned short data_len;
};
#pragma pack(pop)

// Global DNS Servers
extern char dns_servers[10][100];

// Functions
void RetrieveDnsServersFromRegistry(void);
void ChangetoDnsNameFormat(unsigned char *dns, unsigned char *host);
unsigned char *ReadName(unsigned char *reader, unsigned char *buffer, int *count);

#endif