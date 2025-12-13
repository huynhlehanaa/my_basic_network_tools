#include "../include/network_utils.h"

void FillICMPData(char *icmp_data, int datasize) // chuc nang la dien thong tin vao goi ICMP Echo Request
{
    ICMPHeader *icmp_hdr = NULL;
    char *datapart = NULL;

    icmp_hdr = (ICMPHeader *)icmp_data;
    icmp_hdr->i_type = ICMP_ECHO; // Request an ICMP echo
    icmp_hdr->i_code = 0;
    icmp_hdr->i_id = (USHORT)GetCurrentProcessId();
    icmp_hdr->i_cksum = 0;
    icmp_hdr->i_seq = 0;

    datapart = icmp_data + sizeof(ICMPHeader);
    // Place some junk in the buffer
    memset(datapart, 'E', datasize - sizeof(ICMPHeader));
}

USHORT checksum(USHORT *buffer, int size) // chuc nang la tinh toan checksum 16-bit one's complement
{
    unsigned long cksum = 0;

    while (size > 1)
    {
        cksum += *buffer++;
        size -= sizeof(USHORT);
    }
    if (size)
    {
        cksum += *(UCHAR *)buffer;
    }
    cksum = (cksum >> 16) + (cksum & 0xffff);
    cksum += (cksum >> 16);
    return (USHORT)(~cksum);
}