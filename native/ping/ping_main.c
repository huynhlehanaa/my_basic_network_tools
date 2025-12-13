#include "../include/network_utils.h"
#include "ping.h"
#include <stdio.h>
#include <ctype.h>

int main(int argc, char **argv)
{
    char target[256];
    PingResult results[4];
    int record_route, i, sent, received;
    int min_rtt, max_rtt, avg_rtt;

    record_route = 0;

    // Parse arguments
    if (argc > 1)
    {
        if (strcmp(argv[1], "-r") == 0)
        {
            record_route = 1;
            if (argc > 2)
                strcpy(target, argv[2]);
            else
            {
                printf("Nhap dia chi IP/hostname: ");
                scanf("%255s", target);
            }
        }
        else
        {
            strcpy(target, argv[1]);
        }
    }
    else
    {
        printf("Nhap dia chi IP/hostname: ");
        scanf("%255s", target);
    }

    // Call ping function
    if (ping(target, 4, record_route, results) != 0)
    {
        printf("\nPing failed: %s\n", results[0].error);
        printf("\nPress Enter to exit...");
        getchar();
        getchar();
        return 1;
    }

    printf("\nPress Enter to exit...");
    getchar();
    getchar();

    return 0;
}