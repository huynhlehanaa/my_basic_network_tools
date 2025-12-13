package client.model;

import shared.protocol.*;
import java.io.*;
import java.net. Socket;

// Network client - handles persistent connection with server
public class NetworkClient {
    
    private String serverHost;
    private int serverPort;
    
    private Socket socket;
    private ObjectOutputStream out;
    private ObjectInputStream in;
    
    private boolean connected = false;
    
    public NetworkClient(String host, int port) {
        this.serverHost = host;
        this.serverPort = port;
    }
    
    // Connect to server (persistent connection)
    public synchronized boolean connect() throws IOException {
        if (connected) {
            return true;
        }
        
        try {
            System.out.println("[DEBUG] Connecting to " + serverHost + ":" + serverPort);
            socket = new Socket(serverHost, serverPort);
            
            System.out.println("[DEBUG] Creating streams...");
            out = new ObjectOutputStream(socket.getOutputStream());
            out.flush();
            
            in = new ObjectInputStream(socket.getInputStream());
            
            connected = true;
            System.out.println("[INFO] Connected to server");
            
            return true;
            
        } catch (IOException e) {
            disconnect();
            throw e;
        }
    }
    
    // Disconnect from server
    public synchronized void disconnect() {
        connected = false;
        
        try {
            if (in != null) in.close();
        } catch (IOException e) { }
        
        try {
            if (out != null) out.close();
        } catch (IOException e) { }
        
        try {
            if (socket != null) socket.close();
        } catch (IOException e) { }
        
        in = null;
        out = null;
        socket = null;
        
        System.out.println("[INFO] Disconnected from server");
    }
    
    // Send request and get response (using persistent connection)
    public synchronized Response sendRequest(Request request) throws IOException {
        if (!connected) {
            throw new IOException("Not connected to server");
        }
        
        try {
            System.out.println("[DEBUG] Sending request: " + request. getCommand());
            out.writeObject(request);
            out.flush();
            System.out.println("[DEBUG] Request sent");
            
            System.out.println("[DEBUG] Waiting for response...");
            Response response = (Response) in.readObject();
            System.out. println("[DEBUG] Response received");
            
            return response;
            
        } catch (ClassNotFoundException e) {
            throw new IOException("Invalid response from server", e);
        } catch (IOException e) {
            // Connection lost
            disconnect();
            throw new IOException("Connection lost: " + e.getMessage(), e);
        }
    }
    
    // Check if connected
    public boolean isConnected() {
        return connected && socket != null && socket.isConnected() && !socket.isClosed();
    }
    
    public String getServerHost() {
        return serverHost;
    }
    
    public int getServerPort() {
        return serverPort;
    }
    
    public void setServerHost(String host) {
        this.serverHost = host;
    }
    
    public void setServerPort(int port) {
        this.serverPort = port;
    }
}