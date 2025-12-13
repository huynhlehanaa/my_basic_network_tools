package server.model.service;

import server.model.jni.ScanIPNative;

public class ScanService {
    
    private ScanIPNative scanNative;
    
    public ScanService() {
        scanNative = new ScanIPNative();
    }
    
    // Execute network scan
    public String executeScan() {
    	try {
            // Native method giờ trả về string
            return scanNative.scanLocalNetwork();
        } catch (Exception e) {
            return "Error: " + e.getMessage();
        }
    }
}