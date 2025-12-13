package shared.bean;

import java.io.Serializable;

// Traceroute hop
public class TraceHop implements Serializable {
    private static final long serialVersionUID = 1L;
    
    private int hopNumber;
    private boolean success;
    private int[] rtt; // 3 probes
    private String ip;
    private String hostname;
    
    public TraceHop() {
        rtt = new int[3];
    }
    
    public TraceHop(int hopNumber, boolean success, int[] rtt, String ip, String hostname) {
        this.hopNumber = hopNumber;
        this. success = success;
        this. rtt = rtt;
        this.ip = ip;
        this.hostname = hostname;
    }
    
    // Getters & Setters
    public int getHopNumber() { return hopNumber; }
    public void setHopNumber(int hopNumber) { this.hopNumber = hopNumber; }
    
    public boolean isSuccess() { return success; }
    public void setSuccess(boolean success) { this.success = success; }
    
    public int[] getRtt() { return rtt; }
    public void setRtt(int[] rtt) { this.rtt = rtt; }
    
    public String getIp() { return ip; }
    public void setIp(String ip) { this.ip = ip; }
    
    public String getHostname() { return hostname; }
    public void setHostname(String hostname) { this.hostname = hostname; }
}