#include <jni.h>
#include "../include/network_utils.h"
#include "scanip.h"
#include "../include/server_model_jni_ScanIPNative.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <iphlpapi.h>

// Global buffer để lưu output
static char output_buffer[65536];
static int buffer_pos = 0;

// Custom printf - ghi vào buffer
void append_scan_output(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    buffer_pos += vsnprintf(output_buffer + buffer_pos,
                            sizeof(output_buffer) - buffer_pos,
                            format, args);
    va_end(args);
}

// JNI Method: Scan Local Network (trả về string)
// JNI Method: Scan Local Network (trả về string)
// JNI Method: Scan Local Network (trả về string)
JNIEXPORT jstring JNICALL Java_server_model_jni_ScanIPNative_scanLocalNetwork(JNIEnv *env, jobject obj)
{
    ScanResult scanResult;
    char local_ip[50], subnet[50], gateway[50], adapter_name[256];
    unsigned long network, broadcast, total_hosts;
    unsigned long ip_long, subnet_long;
    struct in_addr addr;
    int i;

    // Reset buffer
    memset(output_buffer, 0, sizeof(output_buffer));
    buffer_pos = 0;

    // Get local IP from registry (silent version)
    if (GetLocalIPFromRegistry(local_ip, subnet, gateway, adapter_name) != 0)
    {
        return (*env)->NewStringUTF(env, "Error: Failed to detect active Wi-Fi interface");
    }

    // Convert IP and subnet to long
    ip_long = inet_addr(local_ip);
    subnet_long = inet_addr(subnet);

    // Calculate network range
    network = ip_long & subnet_long;
    broadcast = network | (~subnet_long);
    total_hosts = ntohl(broadcast) - ntohl(network) - 1;

    // Build output
    append_scan_output("\n========== NETWORK SCAN ==========\n\n");
    append_scan_output("Active Interface: %s\n", adapter_name);
    append_scan_output("IP:      %s\n", local_ip);
    append_scan_output("Subnet:  %s\n", subnet);
    append_scan_output("Gateway: %s\n\n", gateway);

    addr.s_addr = network;
    append_scan_output("Network Address:   %s\n", inet_ntoa(addr));

    addr.s_addr = broadcast;
    append_scan_output("Broadcast Address: %s\n", inet_ntoa(addr));

    append_scan_output("Usable Hosts:      %lu\n\n", total_hosts);

    // Perform scan (silent)
    append_scan_output("Scanning network (batch: 25)...\n\n");

    if (ScanNetwork(network, broadcast, total_hosts, &scanResult) != 0)
    {
        return (*env)->NewStringUTF(env, "Error: Network scan failed");
    }

    // Build results
    append_scan_output("========== SCAN RESULTS ==========\n\n");
    append_scan_output("Total Scanned: %lu hosts\n", scanResult.total_hosts);
    append_scan_output("Active:        %d hosts\n", scanResult.active_count);
    append_scan_output("Inactive:      %d hosts\n\n", (int)scanResult.total_hosts - scanResult.active_count);

    if (scanResult.active_count > 0)
    {
        append_scan_output("Active Hosts:\n");
        append_scan_output("%-18s %-12s %s\n", "IP Address", "Status", "Details");
        append_scan_output("------------------------------------------\n");

        for (i = 0; i < scanResult.active_count; i++)
        {
            append_scan_output("%-18s %-12s (RTT: %3dms, TTL: %3d)\n",
                               scanResult.hosts[i].ip,
                               "ACTIVE",
                               scanResult.hosts[i].rtt,
                               scanResult.hosts[i].ttl);
        }
    }

    append_scan_output("\n==================================\n");

    // Trả về kết quả
    return (*env)->NewStringUTF(env, output_buffer);
}