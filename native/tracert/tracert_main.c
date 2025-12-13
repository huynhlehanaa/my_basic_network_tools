#include "../include/network_utils.h"
#include "../include/dns_utils.h"
#include "tracert.h"

int main(int argc, char *argv[])
{
    WSADATA wsaData;
    char target[256];
    TracerouteResult result;

    /* Get target */
    if (argc > 1)
    {
        strcpy(target, argv[1]);
    }
    else
    {
        printf("Nhap hostname hoac IP: ");
        if (scanf("%255s", target) != 1)
            return 1;
    }

    /* Init Winsock */
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        printf("WSAStartup failed\n");
        return 1;
    }

    /* Retrieve DNS servers */
    RetrieveDnsServersFromRegistry();

    /* Perform traceroute */
    if (traceroute(target, &result) != 0)
    {
        printf("\nTraceroute failed: %s\n", result.error);
        WSACleanup();
        return 1;
    }

    /* Cleanup */
    WSACleanup();

    printf("\nPress Enter to exit...");
    getchar();
    getchar();

    return 0;
}