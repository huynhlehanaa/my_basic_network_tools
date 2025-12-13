package server.model.jni.test;

import server.model.jni.DNSNative;

public class TestDNS {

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
        System.out.println("\n========== TEST DNS NATIVE ==========\n");
        
        // Retrieve DNS servers from registry
        System.out.println("Retrieving DNS servers...\n");
        
        DNSNative dns = new DNSNative();
        
        // Test 1: A record
        System.out.println("========== Test 1: A record (google.com) ==========");
        dns.dnsLookup("google.com", 1);  // 1 = A record
        
        // Test 2: MX record
        System.out. println("\n========== Test 2: MX record (gmail.com) ==========");
        dns.dnsLookup("gmail.com", 15);  // 15 = MX record
        
        // Test 3: NS record
        System.out.println("\n========== Test 3: NS record (google.com) ==========");
        dns.dnsLookup("google.com", 2);  // 2 = NS record
        
        System.out.println("\n========== ALL TESTS COMPLETED ==========");
    }
}