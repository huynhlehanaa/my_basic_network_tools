package shared. protocol;

import java.io. Serializable;

// Base request class
public abstract class Request implements Serializable {
    private static final long serialVersionUID = 1L;
    
    protected String command;
    protected long timestamp;
    
    public Request(String command) {
        this. command = command;
        this. timestamp = System.currentTimeMillis();
    }
    
    public String getCommand() { return command; }
    public void setCommand(String command) { this.command = command; }
    
    public long getTimestamp() { return timestamp; }
    public void setTimestamp(long timestamp) { this. timestamp = timestamp; }
}