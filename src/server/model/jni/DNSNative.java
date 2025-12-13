package server.model.jni;

public class DNSNative {
    public native String dnsLookup(String hostname, int queryType);
}