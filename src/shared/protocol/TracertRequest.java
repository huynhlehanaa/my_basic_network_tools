package shared.protocol;

import java.io.Serializable;

// Traceroute request
public class TracertRequest extends Request implements Serializable {
    private static final long serialVersionUID = 1L;
    
    private String target;
    
    public TracertRequest() {
        super("TRACERT");
    }
    
    public TracertRequest(String target) {
        super("TRACERT");
        this.target = target;
    }
    
    // Getters & Setters
    public String getTarget() { return target; }
    public void setTarget(String target) { this.target = target; }
}