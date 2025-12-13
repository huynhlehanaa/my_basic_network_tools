#include <jni.h>
#include "../include/network_utils.h"
#include "ping.h"
#include "../include/server_model_jni_PingNative.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

// Global buffer để lưu output
static char output_buffer[65536];
static int buffer_pos = 0;

// Custom printf - ghi vào buffer thay vì console
void append_output(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    buffer_pos += vsnprintf(output_buffer + buffer_pos,
                            sizeof(output_buffer) - buffer_pos,
                            format, args);
    va_end(args);
}

// JNI Method: Ping (trả về string)
JNIEXPORT jstring JNICALL Java_server_model_jni_PingNative_ping(JNIEnv *env, jobject obj, jstring jtarget, jint count, jboolean recordRoute)
{
    const char *target_str;
    PingResult results[100];
    int i;

    // Reset buffer
    memset(output_buffer, 0, sizeof(output_buffer));
    buffer_pos = 0;

    // Convert jstring
    target_str = (*env)->GetStringUTFChars(env, jtarget, NULL);
    if (target_str == NULL)
    {
        return (*env)->NewStringUTF(env, "Error: Invalid target");
    }

    // Capture output từ ping()

    if (ping(target_str, (int)count, recordRoute ? 1 : 0, results) != 0)
    {
        (*env)->ReleaseStringUTFChars(env, jtarget, target_str);
        return (*env)->NewStringUTF(env, "Ping failed");
    }

    // Build result string
    append_output("\nPinging %s with %d packets:\n\n", target_str, (int)count);

    int success_count = 0;
    int min_rtt = 9999, max_rtt = 0, total_rtt = 0;

    for (i = 0; i < count; i++)
    {
        if (results[i].success)
        {
            append_output("%d Reply from %s: bytes=%d time=%dms TTL=%d\n",
                          i, results[i].ip, results[i].bytes,
                          results[i].rtt, results[i].ttl);
            success_count++;
            total_rtt += results[i].rtt;
            if (results[i].rtt < min_rtt)
                min_rtt = results[i].rtt;
            if (results[i].rtt > max_rtt)
                max_rtt = results[i].rtt;
        }
        else
        {
            append_output("%d Request timed out.\n", i);
        }
    }

    append_output("\n----------------------------------------\n");
    append_output("Ping statistics:\n");
    append_output("    Packets: Sent = %d, Received = %d, Lost = %d",
                  count, success_count, count - success_count);

    if (count > 0)
    {
        append_output(" (%. 0f%% loss)\n", (count - success_count) * 100.0 / count);
    }
    else
    {
        append_output("\n");
    }

    if (success_count > 0)
    {
        append_output("Approximate round trip times in milli-seconds:\n");
        append_output("    Minimum = %dms, Maximum = %dms, Average = %dms\n",
                      min_rtt, max_rtt, total_rtt / success_count);
    }

    (*env)->ReleaseStringUTFChars(env, jtarget, target_str);

    // Trả về kết quả
    return (*env)->NewStringUTF(env, output_buffer);
}