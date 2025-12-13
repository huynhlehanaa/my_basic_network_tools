#include <jni.h>
#include "../include/network_utils.h"
#include "../include/dns_utils.h"
#include "dns.h"
#include "../include/server_model_jni_DNSNative.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

// Global buffer để lưu output
static char output_buffer[65536];
static int buffer_pos = 0;

// Custom printf - ghi vào buffer
void append_dns_output(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    buffer_pos += vsnprintf(output_buffer + buffer_pos,
                            sizeof(output_buffer) - buffer_pos,
                            format, args);
    va_end(args);
}

// Convert query type to string
const char *dns_type_to_string_jni(int type)
{
    switch (type)
    {
    case 1:
        return "A (IPv4)";
    case 2:
        return "NS (Name Server)";
    case 5:
        return "CNAME (Canonical Name)";
    case 6:
        return "SOA (Start of Authority)";
    case 12:
        return "PTR (Reverse DNS)";
    case 15:
        return "MX (Mail Exchange)";
    default:
        return "Unknown";
    }
}

// Convert type code to name
const char *type_code_to_name(int type)
{
    switch (type)
    {
    case 1:
        return "A";
    case 2:
        return "NS";
    case 5:
        return "CNAME";
    case 6:
        return "SOA";
    case 12:
        return "PTR";
    case 15:
        return "MX";
    default:
        return "UNKNOWN";
    }
}

// JNI Method: DNS Lookup (trả về string)
JNIEXPORT jstring JNICALL Java_server_model_jni_DNSNative_dnsLookup(JNIEnv *env, jobject obj, jstring jhostname, jint queryType)
{
    const char *hostname_str;
    unsigned char hostname_buf[256];
    DNSQueryResult result;
    int i;

    // Reset buffer
    memset(output_buffer, 0, sizeof(output_buffer));
    buffer_pos = 0;

    // Convert jstring
            hostname_str = (*env)->GetStringUTFChars(env, jhostname, NULL);
    if (hostname_str == NULL)
    {
        return (*env)->NewStringUTF(env, "Error: Invalid hostname");
    }

    strcpy((char *)hostname_buf, hostname_str);

    // Initialize DNS servers
    RetrieveDnsServersFromRegistry();

    // Gọi dns_query()
    if (dns_query(hostname_buf, (int)queryType, &result) != 0)
    {
        (*env)->ReleaseStringUTFChars(env, jhostname, hostname_str);

        if (strlen(result.error) > 0)
        {
            sprintf(output_buffer, "DNS query failed: %s", result.error);
        }
        else
        {
            strcpy(output_buffer, "DNS query failed");
        }

        return (*env)->NewStringUTF(env, output_buffer);
    }

    // Build result string
    append_dns_output("\nDNS Lookup: %s\n", hostname_str);
    append_dns_output("Query Type: %s\n\n", dns_type_to_string_jni((int)queryType));

    if (result.answer_count == 0)
    {
        append_dns_output("No answers found.\n");
    }
    else
    {
        append_dns_output("Answers (%d):\n", result.answer_count);
        append_dns_output("========================================\n");

        for (i = 0; i < result.answer_count; i++)
        {
            append_dns_output("  Name:  %s\n", result.answers[i].name);
            append_dns_output("  Type:  %s\n", type_code_to_name(result.answers[i].type)); /* ✅ FIX!  */
            append_dns_output("  Value: %s\n", result.answers[i].value);
            append_dns_output("  TTL:   %d seconds\n", result.answers[i].ttl);

            if (i < result.answer_count - 1)
            {
                append_dns_output("\n");
            }
        }

        append_dns_output("========================================\n");
    }

    (*env)->ReleaseStringUTFChars(env, jhostname, hostname_str);

    // Trả về kết quả
    return (*env)->NewStringUTF(env, output_buffer);
}