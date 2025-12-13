#ifndef NETWORK_TYPES_H
#define NETWORK_TYPES_H

#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "advapi32.lib")

/* IP Header */
#pragma pack(push, 1)
typedef struct _iphdr
{
    // unsigned int h_len : 4;        // Do dai header (so luong 32-bit words)
    // unsigned int version : 4;      // Phien ban IP (IPv4 = 4)
    unsigned char ver_ihl;         // Version + IHL
    unsigned char tos;             // Type of service
    unsigned short total_len;      // Tong do dai goi tin
    unsigned short ident;          // ID dinh danh
    unsigned short frag_and_flags; // Co phan manh
    unsigned char ttl;             // Time to live
    unsigned char proto;           // Giao thuc (TCP, UDP, etc.)
    unsigned short checksum;       // Checksum cua IP header

    unsigned int sourceIP; // IP nguon
    unsigned int destIP;   // IP dich
} IpHeader;

/* ICMP Header */
typedef struct _icmphdr
{
    BYTE i_type;    // Loai ICMP (8=Echo Request, 0=Echo Reply)
    BYTE i_code;    // Ma phu
    USHORT i_cksum; // Checksum
    USHORT i_id;    // ID cua process
    USHORT i_seq;   // So thu tu goi tin
    // This is not the standard header, but we reserve space for time
    ULONG timestamp; // Thoi gian gui (de tinh RTT)
} ICMPHeader;
#pragma pack(pop)

/* Macros */
#define IP_VERSION(ver_ihl) ((ver_ihl) >> 4)
#define IP_HLEN(ver_ihl) ((ver_ihl) & 0x0F)

#define ICMP_ECHO 8
#define ICMP_ECHOREPLY 0
#define ICMP_MIN 8
#define PACKET_SIZE 32
#define MAX_PACKET 1024

USHORT checksum(USHORT *buffer, int size);
void FillICMPData(char *icmp_data, int datasize);

#endif