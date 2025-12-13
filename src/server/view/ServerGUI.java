package server.view;

import server.controller.ServerController;
import javax.swing.*;
import javax.swing.border.*;
import java.awt.*;
import java.awt.event.*;
import java.text.SimpleDateFormat;
import java.util.Date;

// Server GUI - Main window
public class ServerGUI extends JFrame implements ServerController.ServerGUICallback {
    
    private ServerController serverController;
    
    // Components
    private JTextArea logArea;
    private JScrollPane scrollPane;
    private JButton startButton;
    private JButton stopButton;
    private JButton clearButton;
    private JLabel statusLabel;
    private JLabel clientCountLabel;
    private JTextField portField;
    
    private boolean isRunning = false;
    private SimpleDateFormat timeFormat = new SimpleDateFormat("HH:mm:ss");
    
    public ServerGUI() {
        initComponents();
        setupLayout();
        setupListeners();
        
        // Load native library
        try {
            String libPath = System.getProperty("user.dir") + "\\lib\\windows\\my_basic_network_tools.dll";
            System.load(libPath);
        } catch (UnsatisfiedLinkError e) {
            log("[ERROR] Failed to load native library!");
            log("[ERROR] Make sure my_basic_network_tools.dll is in lib/windows/");
            JOptionPane.showMessageDialog(this,
                "Failed to load native library!\nMake sure my_basic_network_tools.dll is in lib/windows/",
                "Error",
                JOptionPane.ERROR_MESSAGE);
        }
        
        serverController = new ServerController(8888);
        serverController.setGUICallback(this);
    }
    
    private void initComponents() {
        // Frame settings
        setTitle("Network Tools Server");
        setSize(900, 700);
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setLocationRelativeTo(null);
        
        // Log area (black background, green text like terminal)
        logArea = new JTextArea();
        logArea. setEditable(false);
        logArea.setFont(new Font("Consolas", Font. PLAIN, 11));
        logArea.setBackground(new Color(240, 248, 255)); // AliceBlue like clients
        logArea.setForeground(Color.BLACK);
        logArea.setLineWrap(false);
        logArea.setWrapStyleWord(false);
        scrollPane = new JScrollPane(logArea);
        scrollPane.setVerticalScrollBarPolicy(JScrollPane.VERTICAL_SCROLLBAR_ALWAYS);
        scrollPane.setHorizontalScrollBarPolicy(JScrollPane.HORIZONTAL_SCROLLBAR_AS_NEEDED);
        
        // Port spinner (like timeout spinner in clients)
        portField = new JTextField("8888", 6);
        portField.setFont(new Font("Arial", Font.PLAIN, 12));
        
        // Start button (green like clients)
        startButton = new JButton("Start Server");
        startButton.setFont(new Font("Arial", Font.BOLD, 12));
        startButton.setBackground(new Color(60, 179, 113)); // MediumSeaGreen
        startButton.setForeground(Color.BLACK);
        startButton.setFocusPainted(false);
        
        // Stop button (red like clear button in clients)
        stopButton = new JButton("Stop Server");
        stopButton.setFont(new Font("Arial", Font.BOLD, 12));
        stopButton. setBackground(new Color(220, 20, 60)); // Crimson
        stopButton.setForeground(Color. BLUE);
        stopButton.setFocusPainted(false);
        stopButton.setEnabled(false);
        
        // Clear button
        clearButton = new JButton("Clear Log");
        clearButton. setFont(new Font("Arial", Font.PLAIN, 12));
        clearButton.setBackground(new Color(70, 130, 180)); // SteelBlue
        clearButton.setForeground(Color. BLACK);
        clearButton.setFocusPainted(false);
        
        // Status labels
        statusLabel = new JLabel("Status: Not running");
        statusLabel.setFont(new Font("Arial", Font. PLAIN, 11));
        statusLabel.setForeground(Color.BLACK);
        
        clientCountLabel = new JLabel("Connected clients: 0");
        clientCountLabel.setFont(new Font("Arial", Font.PLAIN, 11));
    }
    
    private void setupLayout() {
        JPanel mainPanel = new JPanel(new BorderLayout(10, 10));
        mainPanel.setBorder(new EmptyBorder(10, 10, 10, 10));
        
        // Server Configuration Panel
        mainPanel.add(createServerConfigPanel(), BorderLayout. NORTH);
        
        // Log Panel
        mainPanel.add(createLogPanel(), BorderLayout.CENTER);
        
        // Status Panel
        mainPanel.add(createStatusPanel(), BorderLayout. SOUTH);
        
        add(mainPanel);
    }
    
    private JPanel createServerConfigPanel() {
        JPanel panel = new JPanel(new BorderLayout(10, 5));
        panel.setBorder(BorderFactory.createTitledBorder(
            BorderFactory.createLineBorder(new Color(70, 130, 180), 2),
            "Server Configuration",
            TitledBorder. LEFT,
            TitledBorder.TOP,
            new Font("Arial", Font.BOLD, 12),
            new Color(70, 130, 180)
        ));
        
        // Input panel
        JPanel inputPanel = new JPanel(new FlowLayout(FlowLayout.LEFT, 10, 5));
        
        inputPanel.add(new JLabel("Server Port:"));
        inputPanel. add(portField);
        
        // Buttons panel
        JPanel buttonsPanel = new JPanel(new FlowLayout(FlowLayout. RIGHT, 10, 5));
        buttonsPanel.add(startButton);
        buttonsPanel.add(stopButton);
        buttonsPanel.add(clearButton);
        
        panel.add(inputPanel, BorderLayout. WEST);
        panel.add(buttonsPanel, BorderLayout. EAST);
        
        return panel;
    }
    
    private JPanel createLogPanel() {
        JPanel panel = new JPanel(new BorderLayout(5, 5));
        panel. setBorder(BorderFactory.createTitledBorder(
            BorderFactory.createLineBorder(new Color(106, 90, 205), 2),
            "Server Log",
            TitledBorder.LEFT,
            TitledBorder.TOP,
            new Font("Arial", Font. BOLD, 12),
            new Color(106, 90, 205)
        ));
        
        panel.add(scrollPane, BorderLayout.CENTER);
        
        return panel;
    }
    
    private JPanel createStatusPanel() {
        JPanel panel = new JPanel(new BorderLayout(10, 5));
        panel. setBorder(new EmptyBorder(5, 0, 0, 0));
        
        // Left side - status info
        JPanel infoPanel = new JPanel(new FlowLayout(FlowLayout. LEFT, 10, 0));
        infoPanel.add(statusLabel);
        infoPanel.add(new JLabel("|"));
        infoPanel.add(clientCountLabel);
        
        panel.add(infoPanel, BorderLayout.WEST);
        
        return panel;
    }
    
    private void setupListeners() {
        // Start button
        startButton.addActionListener(e -> startServer());
        
        // Stop button
        stopButton.addActionListener(e -> stopServer());
        
        // Clear button
        clearButton.addActionListener(e -> {
            logArea.setText("");
            log("[INFO] Log cleared");
        });
        
        // Window closing
        addWindowListener(new WindowAdapter() {
            @Override
            public void windowClosing(WindowEvent e) {
                if (isRunning) {
                    int choice = JOptionPane.showConfirmDialog(
                        ServerGUI.this,
                        "Server is running. Do you want to stop it and exit?",
                        "Confirm Exit",
                        JOptionPane. YES_NO_OPTION
                    );
                    if (choice == JOptionPane.YES_OPTION) {
                        stopServer();
                    } else {
                        setDefaultCloseOperation(JFrame. DO_NOTHING_ON_CLOSE);
                        return;
                    }
                }
                System.exit(0);
            }
        });
    }
    
    private void startServer() {
        String portText = portField.getText(). trim();
        
        try {
            int port = Integer.parseInt(portText);
            
            // Validate port range
            if (port < 1024 || port > 65535) {
                JOptionPane.showMessageDialog(this, 
                    "Port must be between 1024 and 65535!", 
                    "Error", 
                    JOptionPane.ERROR_MESSAGE);
                return;
            }
            
            // Update controller
            serverController = new ServerController(port);
            serverController.setGUICallback(this);
            
            // Start server in background thread
            new Thread(() -> {
                try {
                    serverController.start();
                } catch (Exception ex) {
                    SwingUtilities.invokeLater(() -> {
                        log("[ERROR] Failed to start server: " + ex. getMessage());
                        updateStatus(false);
                    });
                }
            }).start();
            
            // Update UI
            isRunning = true;
            updateStatus(true);
            portField.setEnabled(false);
            
            log("╔════════════════════════════════════════════════════════╗");
            log("║             Server Started Successfully                ║");
            log("╚════════════════════════════════════════════════════════╝");
            log("Listening on port " + port);
            log("Waiting for client connections...");
            
        } catch (NumberFormatException ex) {
            JOptionPane.showMessageDialog(this, 
                "Invalid port number! Please enter a valid port (1024-65535).", 
                "Error", 
                JOptionPane.ERROR_MESSAGE);
        }
    }
    
    private void stopServer() {
        if (serverController != null) {
            serverController.stop();
            isRunning = false;
            updateStatus(false);
            portField.setEnabled(true);
            
            log("");
            log("╔════════════════════════════════════════════════════════╗");
            log("║                     Server Stopped                     ║");
            log("╚════════════════════════════════════════════════════════╝");
        }
    }
    
    private void updateStatus(boolean running) {
        if (running) {
            statusLabel.setText("Status: Running");
            statusLabel.setForeground(new Color(60, 179, 113));
            startButton.setEnabled(false);
            stopButton.setEnabled(true);
        } else {
            statusLabel.setText("Status: Not running");
            statusLabel.setForeground(Color. RED);
            startButton.setEnabled(true);
            stopButton.setEnabled(false);
        }
    }
    
    // Log message to text area
    public void log(String message) {
        SwingUtilities.invokeLater(() -> {
            String timestamp = timeFormat.format(new Date());
            logArea.append("[" + timestamp + "] " + message + "\n");
            logArea.setCaretPosition(logArea.getDocument().getLength());
        });
    }
    
    // Update client count
    public void updateClientCount(int count) {
        SwingUtilities.invokeLater(() -> {
            clientCountLabel.setText("Connected clients: " + count);
        });
    }
    
    @Override
    public void onLog(String message) {
        log(message);
    }
    
    @Override
    public void onClientCountChanged(int count) {
        updateClientCount(count);
    }
}