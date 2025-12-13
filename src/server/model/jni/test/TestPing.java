package server.model.jni.test;

import server.model.jni.PingNative;

public class TestPing {

    static {
        try {
            // Load DLL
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
        System.out.println("\n========== TEST PING NATIVE ==========\n");
        
        PingNative ping = new PingNative();
        
        ping.ping("8.8.8.8", 4, false);
        ping.ping("google.com", 4, false);
        ping. ping("127.0.0.1", 4, false);
        
        System.out.println("========== ALL TESTS COMPLETED ==========");
    }
}