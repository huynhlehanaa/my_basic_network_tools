package server.model.jni.test;

import server.model.jni.ScanIPNative;

public class TestScanIP {

    static {
        try {
            String dllPath = System.getProperty("user.dir") + 
                           "\\lib\\windows\\my_basic_network_tools.dll";
            System.load(dllPath);
            System.out.println("DLL loaded: " + dllPath);
        } catch (UnsatisfiedLinkError e) {
            System.err.println("Failed to load DLL: " + e.getMessage());
            e.printStackTrace();
            System. exit(1);
        }
    }

    public static void main(String[] args) {
        System.out.println("\n========== TEST SCAN IP NATIVE ==========\n");
        
        ScanIPNative scanner = new ScanIPNative();
        scanner.scanLocalNetwork();
        
        System.out.println("\n========== TEST COMPLETED ==========");
    }
}