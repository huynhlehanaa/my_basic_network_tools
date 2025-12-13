package shared. protocol;

import java.io. Serializable;

// Response from server
public class Response implements Serializable {
    private static final long serialVersionUID = 1L;
    
    private String status; // "SUCCESS" or "ERROR"
    private String data;   // Result data or error message
    private long timestamp;
    
    public Response() {
        this.timestamp = System.currentTimeMillis();
    }
    
    public Response(String status, String data) {
        this.status = status;
        this.data = data;
        this.timestamp = System.currentTimeMillis();
    }
    
    public Response(boolean success, String data) {
        this.status = success ? "SUCCESS" : "ERROR";
        this.data = data;
        this.timestamp = System.currentTimeMillis();
    }
    
    // Getters & Setters
    public String getStatus() { return status; }
    public void setStatus(String status) { this. status = status; }
    
    public String getData() { return data; }
    public void setData(String data) { this.data = data; }
    
    public long getTimestamp() { return timestamp; }
    public void setTimestamp(long timestamp) { this.timestamp = timestamp; }
    
    public boolean isSuccess() {
        return "SUCCESS".equals(status);
    }
}