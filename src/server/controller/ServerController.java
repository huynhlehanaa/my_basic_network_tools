package server.controller;

import server.model.service.*;
import shared.protocol.*;
import java.io.*;
import java.net.*;
import java.util.*;
import java.util.concurrent.*;

// Server controller - manages client connections and request processing
public class ServerController {
    
    private int port;
    private ServerSocket serverSocket;
    private ExecutorService clientThreadPool;      // Pool cho client connections
    private ExecutorService requestThreadPool;     // Pool cho request processing
    private volatile boolean isRunning;
    
    // Services
    private PingService pingService;
    private DNSService dnsService;
    private ScanService scanService;
    private TracertService tracertService;
    
    // Client tracking
    private Set<Socket> activeClients;
    
    // GUI callback (optional)
    private ServerGUICallback guiCallback;
    
    public ServerController(int port) {
        this.port = port;
        this.clientThreadPool = Executors.newCachedThreadPool();        // Unlimited threads cho clients
        this.requestThreadPool = Executors.newFixedThreadPool(10);      // Max 10 requests đồng thời
        this.isRunning = false;
        this.activeClients = Collections.synchronizedSet(new HashSet<>());
        
        // Initialize services
        this.pingService = new PingService();
        this.dnsService = new DNSService();
        this.scanService = new ScanService();
        this.tracertService = new TracertService();
    }
    
    //Set GUI callback for logging
    public void setGUICallback(ServerGUICallback callback) {
        this.guiCallback = callback;
    }
    
    // Start server
    public void start() throws IOException {
        if (isRunning) {
            return;
        }
        
        serverSocket = new ServerSocket(port);
        isRunning = true;
        
        // Accept connections
        while (isRunning) {
            try {
                Socket clientSocket = serverSocket.accept();
                activeClients.add(clientSocket);
                updateClientCount();
                
                String clientAddr = clientSocket.getInetAddress().getHostAddress();
                log("");
                log("Client connected: " + clientAddr);
                
                // Handle client in thread pool
                clientThreadPool.execute(() -> handleClient(clientSocket));
                
            } catch (IOException e) {
                if (isRunning) {
                    log("Error accepting client: " + e.getMessage());
                }
            }
        }
    }
    
    // Stop server
    public void stop() {
        if (!isRunning) {
            return;
        }
        
        isRunning = false;
        
        try {
            // Close all client connections
            synchronized (activeClients) {
                for (Socket client : activeClients) {
                    try {
                        client.close();
                    } catch (IOException e) {
                        // Ignore
                    }
                }
                activeClients.clear();
            }
            
            // Close server socket
            if (serverSocket != null && !serverSocket.isClosed()) {
                serverSocket.close();
            }
            
            // Shutdown thread pool
            clientThreadPool.shutdown();
            requestThreadPool.shutdown();
            
            try {
                clientThreadPool.awaitTermination(5, TimeUnit.SECONDS);
                requestThreadPool.awaitTermination(5, TimeUnit.SECONDS);
            } catch (InterruptedException e) {
                clientThreadPool.shutdownNow();
                requestThreadPool.shutdownNow();
            }
            
        } catch (IOException e) {
            log("Error stopping server: " + e. getMessage());
        }
    }
    
    // Handle client connection (persistent - multiple requests)
    private void handleClient(Socket clientSocket) {
        String clientAddr = clientSocket.getInetAddress().getHostAddress();
        
        ObjectOutputStream out = null;
        ObjectInputStream in = null;
        
        try {
            // Create streams
            out = new ObjectOutputStream(clientSocket.getOutputStream());
            out.flush();
            
            in = new ObjectInputStream(clientSocket.getInputStream());
            
            // LOOP to handle multiple requests
            while (isRunning && !clientSocket.isClosed()) {
                try {
                    // Read request
                    log("Waiting for request...\n");
                    Request request = (Request) in.readObject();
                    
                    log("Received " + request.getCommand() + " from " + clientAddr);
                    
                    // Process request in separate thread (non-blocking)
                    ObjectOutputStream finalOut = out;
                    requestThreadPool.execute(() -> {
                    	try {
                    		long startTime = System.currentTimeMillis();
                            
                            // Process request
                            Response response = processRequest(request, clientAddr);
                            
                            long duration = System.currentTimeMillis() - startTime;
                            
                           // Synchronized write to output stream
                            synchronized (finalOut) {
                                finalOut.writeObject(response);
                                finalOut.flush();
                            }
                            log("Request " + request.getCommand() + "processed in " + duration + "ms");
                            log("Response " + request.getCommand() + "sent to " + clientAddr);
                    	}
                    	catch (Exception e)
                    	{
                    		log("Error processing request from " + clientAddr + ": " + e.getMessage());
                    	}
                    });
                    
                } catch (EOFException e) {
                    // Client closed connection gracefully
                    log("Client closed connection: " + clientAddr);
                    break;
                } catch (Exception e) {
                    log("Error processing request from " + clientAddr + ": " + e.getMessage());
                    break;
                }
            }
        } catch (Exception e) {
            log("Error handling client " + clientAddr + ": " + e.getMessage());
        } finally {
            // Close resources
            try {
                if (in != null) in.close();
            } catch (IOException e) { }
            
            try {
                if (out != null) out.close();
            } catch (IOException e) { }
            
            try {
                clientSocket.close();
                activeClients.remove(clientSocket);
                updateClientCount();
                log("Client disconnected: " + clientAddr);
            } catch (IOException e) {
                // Ignore
            }
        }
    }
    
    // Process request based on command
    private Response processRequest(Request request, String clientAddr) {
        try {
            String result = null;
            
            switch (request.getCommand()) {
                case "PING":
                    PingRequest pingReq = (PingRequest) request;
                    log("[PING] Target: " + pingReq.getTarget());
                    result = pingService.executePing(pingReq.getTarget(), 4, false);
                    break;
                    
                case "DNS":
                    DNSRequest dnsReq = (DNSRequest) request;
                    log("[DNS] Hostname: " + dnsReq. getHostname() + ", Type: " + dnsReq.getQueryType());
                    result = dnsService.executeDNSLookup(dnsReq. getHostname(), 
                                                          dnsReq.getQueryType());
                    break;
                    
                case "SCAN":
                    log("[SCAN] Starting network scan");
                    result = scanService. executeScan();
                    break;
                    
                case "TRACERT":
                    TracertRequest tracertReq = (TracertRequest) request;
                    log("[TRACERT] Target: " + tracertReq. getTarget());
                    result = tracertService.executeTraceroute(tracertReq.getTarget());
                    break;
                    
                default:
                    return new Response(false, "Unknown command: " + request.getCommand());
            }
            
            return new Response(true, result);
            
        } catch (Exception e) {
            log("Error processing request: " + e.getMessage());
            return new Response(false, "Server error: " + e.getMessage());
        }
    }
    
    // Log message
    private void log(String message) {
        System.out.println(message);
        if (guiCallback != null) {
            guiCallback.onLog(message);
        }
    }
    
    // Update client count
    private void updateClientCount() {
        if (guiCallback != null) {
            guiCallback.onClientCountChanged(activeClients.size());
        }
    }
    
    public int getPort() {
        return port;
    }
    
    public boolean isRunning() {
        return isRunning;
    }
    
    // Interface for GUI callbacks
    public interface ServerGUICallback {
        void onLog(String message);
        void onClientCountChanged(int count);
    }
    
    public PingService getPingService() {
        return pingService;
    }

    public DNSService getDnsService() {
        return dnsService;
    }

    public ScanService getScanService() {
        return scanService;
    }

    public TracertService getTracertService() {
        return tracertService;
    }
}