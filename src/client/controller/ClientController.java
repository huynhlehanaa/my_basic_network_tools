package client.controller;

import client.model.NetworkClient;
import shared.protocol.*;

//Client controller - business logic for client operations
public class ClientController {
    
    private NetworkClient networkClient;
    
    public ClientController(String serverHost, int serverPort) {
        this.networkClient = new NetworkClient(serverHost, serverPort);
    }
    
    // Connect to server
    public boolean connect() {
        try {
            return networkClient.connect();
        } catch (Exception e) {
            System.err.println("Connection failed: " + e.getMessage());
            return false;
        }
    }
    
    // Disconnect from server
    public void disconnect() {
        networkClient.disconnect();
    }
    
    // Check connection status
    public boolean isConnected() {
        return networkClient.isConnected();
    }
    
    // Execute ping command
    public String executePing(String target, int count, boolean recordRoute) {
        try {
            if (!networkClient.isConnected()) {
                return "Error: Not connected to server";
            }
            
            PingRequest request = new PingRequest(target, count, recordRoute);
            Response response = networkClient. sendRequest(request);
            
            if (response.isSuccess()) {
                return response.getData();
            } else {
                return "Error: " + response. getData();
            }
            
        } catch (Exception e) {
            return "Connection error: " + e.getMessage();
        }
    }
    
    // Execute DNS lookup
    public String executeDNSLookup(String hostname, int queryType) {
        try {
            if (!networkClient.isConnected()) {
                return "Error: Not connected to server";
            }
            
            DNSRequest request = new DNSRequest(hostname, queryType);
            Response response = networkClient.sendRequest(request);
            
            if (response.isSuccess()) {
                return response.getData();
            } else {
                return "Error: " + response.getData();
            }
            
        } catch (Exception e) {
            return "Connection error: " + e.getMessage();
        }
    }
    
    // Execute network scan
    public String executeNetworkScan() {
        try {
            if (!networkClient.isConnected()) {
                return "Error: Not connected to server";
            }
            
            ScanRequest request = new ScanRequest();
            Response response = networkClient.sendRequest(request);
            
            if (response.isSuccess()) {
                return response.getData();
            } else {
                return "Error: " + response.getData();
            }
            
        } catch (Exception e) {
            return "Connection error: " + e.getMessage();
        }
    }
    
    // Execute traceroute
    public String executeTraceroute(String target) {
        try {
            if (!networkClient.isConnected()) {
                return "Error: Not connected to server";
            }
            
            TracertRequest request = new TracertRequest(target);
            Response response = networkClient.sendRequest(request);
            
            if (response.isSuccess()) {
                return response. getData();
            } else {
                return "Error: " + response.getData();
            }
            
        } catch (Exception e) {
            return "Connection error: " + e.getMessage();
        }
    }
    
    // Get server info
    public String getServerInfo() {
        return networkClient.getServerHost() + ":" + networkClient. getServerPort();
    }
    
    // Update server settings
    public void updateServerSettings(String host, int port) {
        networkClient.setServerHost(host);
        networkClient.setServerPort(port);
    }
}