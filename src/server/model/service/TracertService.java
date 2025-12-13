package server.model.service;

import server.model.jni.TracertNative;

public class TracertService {
    
    private TracertNative tracertNative;
    
    public TracertService() {
        tracertNative = new TracertNative();
    }
    
    // Execute traceroute
    public String executeTraceroute(String target) {
    	try {
            // Native method giờ trả về string
            return tracertNative.traceroute(target);
        } catch (Exception e) {
            return "Error: " + e.getMessage();
        }
    }
}