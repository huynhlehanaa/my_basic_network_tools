package shared.bean;

import java.io.Serializable;

// DNS record (answer)
public class DNSRecord implements Serializable {
    private static final long serialVersionUID = 1L;
    
    private String name;
    private String type;
    private String value;
    private int ttl;
    
    public DNSRecord() {}
    
    public DNSRecord(String name, String type, String value, int ttl) {
        this.name = name;
        this.type = type;
        this.value = value;
        this.ttl = ttl;
    }
    
    // Getters & Setters
    public String getName() { return name; }
    public void setName(String name) { this.name = name; }
    
    public String getType() { return type; }
    public void setType(String type) { this.type = type; }
    
    public String getValue() { return value; }
    public void setValue(String value) { this.value = value; }
    
    public int getTtl() { return ttl; }
    public void setTtl(int ttl) { this.ttl = ttl; }
}