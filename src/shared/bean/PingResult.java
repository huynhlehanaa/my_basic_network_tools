package shared.bean;

import java.io.Serializable;

public class PingResult implements Serializable {
    private static final long serialVersionUID = 1L;
    
    private boolean success;
    private String ip;
    private int bytes;
    private int rtt;
    private int ttl;
    private String error;
    
    public PingResult() {}
    
    public PingResult(boolean success, String ip, int bytes, int rtt, int ttl) {
        this.success = success;
        this.ip = ip;
        this.bytes = bytes;
        this.rtt = rtt;
        this.ttl = ttl;
    }
    
    // Getters & Setters
    public boolean isSuccess() { return success; }
    public void setSuccess(boolean success) { this.success = success; }
    
    public String getIp() { return ip; }
    public void setIp(String ip) { this.ip = ip; }
    
    public int getBytes() { return bytes; }
    public void setBytes(int bytes) { this.bytes = bytes; }
    
    public int getRtt() { return rtt; }
    public void setRtt(int rtt) { this.rtt = rtt; }
    
    public int getTtl() { return ttl; }
    public void setTtl(int ttl) { this.ttl = ttl; }
    
    public String getError() { return error; }
    public void setError(String error) { this.error = error; }
}