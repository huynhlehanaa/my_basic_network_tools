#include "../include/network_utils.h"
#include "scanip.h"

int main()
{
    WSADATA wsaData;
    char local_ip_str[50], subnet_str[50];
    unsigned long local_ip, subnet, network, broadcast, host_count;
    ScanResult result;
    char choice;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        printf("WSAStartup failed\n");
        return 1;
    }

    if (GetLocalIPFromRegistry(local_ip_str, subnet_str) != 0)
    {
        printf("Cannot get local IP from registry\n");
        WSACleanup();
        return 1;
    }

    local_ip = inet_addr(local_ip_str);
    subnet = inet_addr(subnet_str);

    CalculateNetworkRange(local_ip, subnet, &network, &broadcast, &host_count);

    printf("\nDo you want to scan %lu hosts?  (y/n): ", host_count);
    choice = getchar();

    if (choice != 'y' && choice != 'Y')
    {
        printf("Scan cancelled\n");
        WSACleanup();
        return 0;
    }

    if (ScanNetwork(network, broadcast, host_count, &result) != 0)
    {
        printf("Scan failed\n");
        WSACleanup();
        return 1;
    }

    WSACleanup();

    printf("\nPress Enter to exit...");
    getchar();
    getchar();

    return 0;
}