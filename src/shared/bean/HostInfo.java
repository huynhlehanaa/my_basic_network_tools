package shared.bean;

import java.io.Serializable;

public class HostInfo implements Serializable {
    private static final long serialVersionUID = 1L;
    
    private String ip;
    private boolean active;
    private int rtt;
    private int ttl;
    
    public HostInfo() {}
    
    public HostInfo(String ip, boolean active, int rtt, int ttl) {
        this.ip = ip;
        this.active = active;
        this.rtt = rtt;
        this.ttl = ttl;
    }
    
    // Getters & Setters
    public String getIp() { return ip; }
    public void setIp(String ip) { this.ip = ip; }
    
    public boolean isActive() { return active; }
    public void setActive(boolean active) { this.active = active; }
    
    public int getRtt() { return rtt; }
    public void setRtt(int rtt) { this.rtt = rtt; }
    
    public int getTtl() { return ttl; }
    public void setTtl(int ttl) { this. ttl = ttl; }
}