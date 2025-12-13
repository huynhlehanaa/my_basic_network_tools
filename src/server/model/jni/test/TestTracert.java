package server.model.jni.test;

import server.model.jni.TracertNative;

public class TestTracert {

    static {
        try {
            String dllPath = System.getProperty("user.dir") + 
                           "\\lib\\windows\\my_basic_network_tools.dll";
            System.load(dllPath);
            System.out.println("DLL loaded: " + dllPath);
        } catch (UnsatisfiedLinkError e) {
            System.err.println("Failed to load DLL: " + e.getMessage());
            e.printStackTrace();
            System.exit(1);
        }
    }

    public static void main(String[] args) {
        System.out.println("\n========== TEST TRACEROUTE NATIVE ==========\n");
        
        TracertNative tracert = new TracertNative();
        
        // ✅ Test 1: Trace to Google DNS
        System.out.println("========== Test 1: Trace to 8.8.8.8 ==========\n");
        tracert.traceroute("8.8.8.8");
        
        // ✅ Test 2: Trace to google.com
        System.out. println("\n\n========== Test 2: Trace to google. com ==========\n");
        tracert.traceroute("google.com");
        
        System.out.println("\n========== ALL TESTS COMPLETED ==========");
    }
}