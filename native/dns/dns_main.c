#include "../include/dns_utils.h"
#include "dns.h"
#include <stdio.h>

void print_menu()
{
    printf("\n========== DNS Query Types ==========\n");
    printf("1. A     - IPv4 Address\n");
    printf("2. NS    - Name Server\n");
    printf("3. CNAME - Canonical Name (Alias)\n");
    printf("4. SOA   - Start of Authority\n");
    printf("5. PTR   - Pointer (Reverse DNS)\n");
    printf("6. MX    - Mail Exchange\n");
    printf("0. Query ALL types\n");
    printf("=====================================\n");
}

int main()
{
    unsigned char hostname[100];
    WSADATA wsaData;
    int choice, query_type;

    /* Retrieve DNS servers */
    RetrieveDnsServersFromRegistry();

    /* Init Winsock */
    printf("\nInitialising Winsock...");
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        printf("Failed. Error Code : %d", WSAGetLastError());
        return 1;
    }
    printf("Initialised.\n");

    /* Get hostname */
    printf("\nEnter Hostname to Lookup: ");
    fgets((char *)hostname, sizeof(hostname), stdin);
    hostname[strcspn((char *)hostname, "\n")] = 0;

    /* Show menu */
    print_menu();
    printf("Enter your choice: ");
    scanf("%d", &choice);
    getchar(); /* Clear newline */

    if (choice == 0) /* Query ALL types */
    {
        int types[] = {T_A, T_NS, T_CNAME, T_MX, T_PTR, T_SOA};
        int i;

        for (i = 0; i < 6; i++)
        {
            printf("\n========================================\n");
            ngethostbyname(hostname, types[i]);
            printf("========================================\n");
        }
    }
    else
    {
        /* Map choice to query type */
        switch (choice)
        {
        case 1:
            query_type = T_A;
            break;
        case 2:
            query_type = T_NS;
            break;
        case 3:
            query_type = T_CNAME;
            break;
        case 4:
            query_type = T_SOA;
            break;
        case 5:
            query_type = T_PTR;
            break;
        case 6:
            query_type = T_MX;
            break;
        default:
            printf("Invalid choice!\n");
            WSACleanup();
            return 1;
        }

        /* Query single type */
        ngethostbyname(hostname, query_type);
    }

    /* Cleanup */
    WSACleanup();

    printf("\nPress Enter to exit...");
    getchar();
    return 0;
}