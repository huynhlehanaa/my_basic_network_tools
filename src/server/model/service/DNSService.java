package server.model.service;

import server.model.jni.DNSNative;

public class DNSService {
    
    private DNSNative dnsNative;
    
    public DNSService() {
        dnsNative = new DNSNative();
    }
    
    // Execute DNS lookup
    public String executeDNSLookup(String hostname, int queryType) {
    	try {
            // Native method giờ trả về string
            return dnsNative.dnsLookup(hostname, queryType);
        } catch (Exception e) {
            return "Error: " + e. getMessage();
        }
    }
}