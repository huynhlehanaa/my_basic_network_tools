#include "../include/dns_utils.h"

char dns_servers[10][100];
// Retrieve the DNS servers from the registry
void RetrieveDnsServersFromRegistry()
{
    HKEY hkey = 0;
    char name[256];

    char *path = "SYSTEM\\CurrentControlSet\\Services\\Tcpip\\Parameters\\Interfaces";

    char *fullpath[256];
    unsigned long s = sizeof(name);
    int dns_count = 0, err, i, j;
    HKEY inter;
    unsigned long count;

    // Open the registry folder
    RegOpenKeyEx(HKEY_LOCAL_MACHINE, path, 0, KEY_READ, &hkey);

    // how many interfaces
    RegQueryInfoKey(hkey, 0, 0, 0, &count, 0, 0, 0, 0, 0, 0, 0);

    // duyet qua tung interface
    for (i = 0; i < count; i++)
    {
        s = 256;
        // Get the interface subkey name
        RegEnumKeyEx(hkey, i, (char *)name, &s, 0, 0, 0, 0);

        // Make the full path
        strcpy((char *)fullpath, path);
        strcat((char *)fullpath, "\\");
        strcat((char *)fullpath, name);

        // Open the full path name
        RegOpenKeyEx(HKEY_LOCAL_MACHINE, (const char *)fullpath, 0, KEY_READ, &inter);

        // Extract the value in Nameserver field
        s = 256;
        err = RegQueryValueEx(inter, "NameServer", 0, 0, (unsigned char *)name, &s);

        if (err == ERROR_SUCCESS && strlen(name) > 0)
        {
            strcpy(dns_servers[dns_count++], name);
        }
    }

    for (i = 0; i < dns_count; i++)
    {
        for (j = 0; j < strlen(dns_servers[i]); j++)
        {
            if (dns_servers[i][j] == ',' || dns_servers[i][j] == ' ')
            {
                strcpy(dns_servers[dns_count++], dns_servers[i] + j + 1);
                dns_servers[i][j] = 0;
            }
        }
    }

    // printf("\nThe following DNS Servers were found on your system...");
    // for (i = 0; i < dns_count; i++)
    // {
    //     printf("\n%d) %s", i + 1, dns_servers[i]);
    // }
}

// this will convert www.google.com to 3www6google3com ;got it :)
void ChangetoDnsNameFormat(unsigned char *dns, unsigned char *host) // chuyen doi hostname sang dinh dang DNS
{
    int lock = 0, i;

    strcat((char *)host, ".");

    for (i = 0; i < (int)strlen((char *)host); i++)
    {
        if (host[i] == '.')
        {
            *dns++ = i - lock;
            for (; lock < i; lock++)
            {
                *dns++ = host[lock];
            }
            lock++; // or lock=i+1;
        }
    }
    *dns++ = '\0';
}

unsigned char *ReadName(unsigned char *reader, unsigned char *buffer, int *count)
{

    // DNS su dung compression de tiet kiem bang thong
    unsigned char *name;
    unsigned int p = 0, jumped = 0, offset;
    int i, j;

    *count = 1;
    name = (unsigned char *)malloc(256);

    name[0] = '\0';

    // read the names in 3www6google3com format
    while (*reader != 0)
    {
        if (*reader >= 192) // neu byte > 192, do la con tro
        {
            offset = (*reader) * 256 + *(reader + 1) - 49152; // 49152 = 11000000 00000000 ;)
            reader = buffer + offset - 1;
            jumped = 1; // we have jumped to another location so counting wont go up!
        }
        else
        {
            name[p++] = *reader;
        }

        reader = reader + 1;

        if (jumped == 0)
            *count = *count + 1; // if we havent jumped to another location then we can count up
    }

    name[p] = '\0'; // string complete
    if (jumped == 1)
    {
        *count = *count + 1; // number of steps we actually moved forward in the packet
    }

    // now convert 3www6google3com0 to www.google.com
    for (i = 0; i < (int)strlen((const char *)name); i++)
    {
        p = name[i];
        for (j = 0; j < (int)p; j++)
        {
            name[i] = name[i + 1];
            i = i + 1;
        }
        name[i] = '.';
    }

    name[i - 1] = '\0'; // remove the last dot

    return name;
}