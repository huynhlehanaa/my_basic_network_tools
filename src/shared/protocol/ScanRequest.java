package shared.protocol;

import java.io.Serializable;

// Network scan request
public class ScanRequest extends Request implements Serializable {
    private static final long serialVersionUID = 1L;
    
    private String network;  // Optional: custom network (e.g.  "192.168.1.0")
    private String subnet;   // Optional: custom subnet (e.g. "255.255.255.0")
    
    public ScanRequest() {
        super("SCAN");
    }
    
    public ScanRequest(String network, String subnet) {
        super("SCAN");
        this.network = network;
        this.subnet = subnet;
    }
    
    // Getters & Setters
    public String getNetwork() { return network; }
    public void setNetwork(String network) { this. network = network; }
    
    public String getSubnet() { return subnet; }
    public void setSubnet(String subnet) { this.subnet = subnet; }
    
    public boolean isLocalScan() {
        return network == null || network.isEmpty();
    }
}