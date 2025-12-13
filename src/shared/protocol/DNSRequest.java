package shared.protocol;

import java.io.Serializable;

// DNS lookup request
public class DNSRequest extends Request implements Serializable {
    private static final long serialVersionUID = 1L;
    
    private String hostname;
    private int queryType; // 1=A, 2=NS, 5=CNAME, 6=SOA, 12=PTR, 15=MX
    
    public DNSRequest() {
        super("DNS");
    }
    
    public DNSRequest(String hostname, int queryType) {
        super("DNS");
        this.hostname = hostname;
        this.queryType = queryType;
    }
    
    // Getters & Setters
    public String getHostname() { return hostname; }
    public void setHostname(String hostname) { this.hostname = hostname; }
    
    public int getQueryType() { return queryType; }
    public void setQueryType(int queryType) { this.queryType = queryType; }
}