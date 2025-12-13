package shared.protocol;

public class TestProtocol {
    
    public static void main(String[] args) {
        System.out.println("========== TEST PROTOCOL ==========\n");
        
        // Test Ping Request
        PingRequest pingReq = new PingRequest("8.8.8.8", 4, false);
        System.out.println("PingRequest:");
        System.out.println("  Command: " + pingReq.getCommand());
        System.out. println("  Target: " + pingReq.getTarget());
        System.out. println("  Count: " + pingReq.getCount());
        System.out.println();
        
        // Test DNS Request
        DNSRequest dnsReq = new DNSRequest("google.com", 1);
        System.out.println("DNSRequest:");
        System.out. println("  Command: " + dnsReq. getCommand());
        System.out.println("  Hostname: " + dnsReq.getHostname());
        System.out. println("  Query Type: " + dnsReq.getQueryType());
        System.out.println();
        
        // Test Scan Request
        ScanRequest scanReq = new ScanRequest();
        System.out.println("ScanRequest:");
        System. out.println("  Command: " + scanReq.getCommand());
        System.out. println("  Local Scan: " + scanReq.isLocalScan());
        System.out.println();
        
        // Test Tracert Request
        TracertRequest traceReq = new TracertRequest("google.com");
        System.out.println("TracertRequest:");
        System.out.println("  Command: " + traceReq.getCommand());
        System. out.println("  Target: " + traceReq.getTarget());
        System.out.println();
        
        // Test Response
        Response response = new Response("SUCCESS", "Ping completed successfully");
        System.out. println("Response:");
        System. out.println("  Status: " + response.getStatus());
        System.out.println("  Data: " + response.getData());
        System.out.println("  Success: " + response.isSuccess());
        
        System.out.println("\n========== TEST COMPLETED ==========");
    }
}