#include <jni.h>
#include "../include/network_utils.h"
#include "../include/dns_utils.h"
#include "tracert.h"
#include "../include/server_model_jni_TracertNative.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

// Global buffer để lưu output
static char output_buffer[65536];
static int buffer_pos = 0;

// Custom printf - ghi vào buffer
void append_tracert_output(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    buffer_pos += vsnprintf(output_buffer + buffer_pos,
                            sizeof(output_buffer) - buffer_pos,
                            format, args);
    va_end(args);
}

// JNI Method: Traceroute (trả về string)
JNIEXPORT jstring JNICALL Java_server_model_jni_TracertNative_traceroute(JNIEnv *env, jobject obj, jstring jtarget)
{
    const char *target_str;
    TracerouteResult result;
    int i, j;

    // Reset buffer
    memset(output_buffer, 0, sizeof(output_buffer));
    buffer_pos = 0;

    // Convert jstring
    target_str = (*env)->GetStringUTFChars(env, jtarget, NULL);
    if (target_str == NULL)
    {
        return (*env)->NewStringUTF(env, "Error: Invalid target");
    }

    // Gọi traceroute
    if (traceroute(target_str, &result) != 0)
    {
        (*env)->ReleaseStringUTFChars(env, jtarget, target_str);

        if (strlen(result.error) > 0)
        {
            sprintf(output_buffer, "Traceroute failed: %s", result.error);
        }
        else
        {
            strcpy(output_buffer, "Traceroute failed");
        }

        return (*env)->NewStringUTF(env, output_buffer);
    }

    // Build result string
    append_tracert_output("\nTracing route to %s [%s]\n", result.target, result.target_ip);
    append_tracert_output("over a maximum of %d hops:\n\n", MAX_HOPS);
    append_tracert_output("%-10s  %-27s  %s\n", "Hop", "RTT(ms)", "Address");
    append_tracert_output("-------------------------------------------------------------\n");

    for (i = 0; i < result.total_hops; i++)
    {
        HopResult *hop = &result.hops[i];

        append_tracert_output("%-5d  ", hop->hop_number);

        // Print RTT for 3 probes
        for (j = 0; j < 3; j++)
        {
            if (hop->rtt[j] < 0)
            {
                append_tracert_output("   *   ");
            }
            else if (hop->rtt[j] < 1)
            {
                append_tracert_output("<1ms   ");
            }
            else
            {
                append_tracert_output("%dms   ", hop->rtt[j]);
            }
        }

        // Print hostname and IP
        if (hop->success)
        {
            if (strlen(hop->hostname) > 0)
            {
                append_tracert_output("  %s [%s]", hop->hostname, hop->ip);
            }
            else
            {
                append_tracert_output("  %s", hop->ip);
            }
        }

        append_tracert_output("\n");
    }

    if (result.reached)
    {
        append_tracert_output("\nTrace complete.\n");
    }
    else
    {
        append_tracert_output("\nMax hops reached. Trace incomplete.\n");
    }

    (*env)->ReleaseStringUTFChars(env, jtarget, target_str);

    // Trả về kết quả
    return (*env)->NewStringUTF(env, output_buffer);
}