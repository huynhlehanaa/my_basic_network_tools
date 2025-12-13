package server.model.service;

import server.model.jni.PingNative;

public class PingService {
    
    private PingNative pingNative;
    
    public PingService() {
        pingNative = new PingNative();
    }
    
    //  Execute ping
    public String executePing(String target, int count, boolean recordRoute) {
    	try {
            // Nhận kết quả từ native method
            String result = pingNative.ping(target, count, recordRoute);
            return result;
        } catch (Exception e) {
            return "Error: " + e.getMessage();
        }
    }
}