package shared.protocol;

import java.io.Serializable;

// Ping request
public class PingRequest extends Request implements Serializable {
    private static final long serialVersionUID = 1L;
    
    private String target;
    private int count;
    private boolean recordRoute;
    
    public PingRequest() {
        super("PING");
    }
    
    public PingRequest(String target, int count, boolean recordRoute) {
        super("PING");
        this.target = target;
        this.count = count;
        this.recordRoute = recordRoute;
    }
    
    // Getters & Setters
    public String getTarget() { return target; }
    public void setTarget(String target) { this. target = target; }
    
    public int getCount() { return count; }
    public void setCount(int count) { this. count = count; }
    
    public boolean isRecordRoute() { return recordRoute; }
    public void setRecordRoute(boolean recordRoute) { this.recordRoute = recordRoute; }
}