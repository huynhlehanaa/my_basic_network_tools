package client.view;

import client.controller.ClientController;
import javax.swing.*;
import javax.swing.border.*;
import java.awt.*;
import java.awt.event.*;

// Client GUI - Main window
public class ClientGUI extends JFrame {
    
    private ClientController controller;
    
    // Connection panel components
    private JTextField hostField;
    private JTextField portField;
    private JButton connectButton;
    private JButton disconnectButton;
    private JLabel statusLabel;
    
    // Tools panel components
    private JButton pingButton;
    private JButton dnsButton;
    private JButton scanButton;
    private JButton tracertButton;
    
    // Result panel
    private JTextArea resultArea;
    private JScrollPane scrollPane;
    private JButton clearButton;
    
    public ClientGUI() {
        controller = new ClientController("localhost", 8888);
        
        initComponents();
        setupLayout();
        setupListeners();
    }
    
    private void initComponents() {
        // Frame settings
        setTitle("Network Tools Client");
        setSize(900, 700);
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setLocationRelativeTo(null);
        
        // Connection components
        hostField = new JTextField("localhost", 15);
        hostField.setFont(new Font("Arial", Font. PLAIN, 12));
        
        portField = new JTextField("8888", 6);
        portField.setFont(new Font("Arial", Font.PLAIN, 12));
        
        connectButton = new JButton("Connect");
        connectButton.setFont(new Font("Arial", Font. BOLD, 12));
        connectButton.setBackground(new Color(60, 179, 113));
        connectButton.setForeground(Color.BLACK);
        connectButton.setFocusPainted(false);
        
        disconnectButton = new JButton("Disconnect");
        disconnectButton.setFont(new Font("Arial", Font.BOLD, 12));
        disconnectButton.setBackground(new Color(220, 20, 60));
        disconnectButton.setForeground(Color. BLUE);
        disconnectButton.setFocusPainted(false);
        disconnectButton.setEnabled(false);
        
        statusLabel = new JLabel("Status: Disconnected");
        statusLabel. setFont(new Font("Arial", Font. PLAIN, 11));
        statusLabel.setForeground(Color.RED);
        
        // Tool buttons
        pingButton = new JButton("Ping");
        pingButton.setFont(new Font("Arial", Font.BOLD, 14));
        pingButton.setBackground(new Color(70, 130, 180));
        pingButton.setForeground(Color.BLACK);
        pingButton.setFocusPainted(false);
        pingButton.setEnabled(false);
        pingButton.setPreferredSize(new Dimension(150, 50));
        
        dnsButton = new JButton("DNS Lookup");
        dnsButton.setFont(new Font("Arial", Font.BOLD, 14));
        dnsButton.setBackground(new Color(255, 140, 0));
        dnsButton.setForeground(Color.BLACK);
        dnsButton.setFocusPainted(false);
        dnsButton. setEnabled(false);
        dnsButton.setPreferredSize(new Dimension(150, 50));
        
        scanButton = new JButton("Network Scan");
        scanButton.setFont(new Font("Arial", Font. BOLD, 14));
        scanButton.setBackground(new Color(106, 90, 205));
        scanButton.setForeground(Color.BLACK);
        scanButton.setFocusPainted(false);
        scanButton.setEnabled(false);
        scanButton.setPreferredSize(new Dimension(150, 50));
        
        tracertButton = new JButton("Traceroute");
        tracertButton.setFont(new Font("Arial", Font.BOLD, 14));
        tracertButton.setBackground(new Color(220, 20, 60));
        tracertButton.setForeground(Color.BLACK);
        tracertButton.setFocusPainted(false);
        tracertButton.setEnabled(false);
        tracertButton.setPreferredSize(new Dimension(150, 50));
        
        // Clear button
        clearButton = new JButton("Clear Results");
        clearButton.setFont(new Font("Arial", Font. PLAIN, 12));
        clearButton.setBackground(new Color(70, 130, 180));
        clearButton.setForeground(Color.BLACK);
        clearButton.setFocusPainted(false);
        
        // Result area
        resultArea = new JTextArea();
        resultArea.setEditable(false);
        resultArea.setFont(new Font("Consolas", Font.PLAIN, 11));
        resultArea.setBackground(new Color(240, 248, 255));
        resultArea.setForeground(Color. BLACK);
        resultArea.setLineWrap(false);
        resultArea.setWrapStyleWord(false);
        scrollPane = new JScrollPane(resultArea);
        scrollPane.setVerticalScrollBarPolicy(JScrollPane.VERTICAL_SCROLLBAR_ALWAYS);
        scrollPane.setHorizontalScrollBarPolicy(JScrollPane.HORIZONTAL_SCROLLBAR_AS_NEEDED);
    }
    
    private void setupLayout() {
        JPanel mainPanel = new JPanel(new BorderLayout(10, 10));
        mainPanel.setBorder(new EmptyBorder(10, 10, 10, 10));
        
        // Connection panel
        mainPanel.add(createConnectionPanel(), BorderLayout.NORTH);
        
        // Tools panel (left)
        mainPanel.add(createToolsPanel(), BorderLayout. WEST);
        
        // Result panel (center)
        mainPanel.add(createResultPanel(), BorderLayout.CENTER);
        
        // Status panel (bottom)
        mainPanel.add(createStatusPanel(), BorderLayout.SOUTH);
        
        add(mainPanel);
    }
    
    private JPanel createConnectionPanel() {
        JPanel panel = new JPanel(new BorderLayout(10, 5));
        panel.setBorder(BorderFactory.createTitledBorder(
            BorderFactory.createLineBorder(new Color(70, 130, 180), 2),
            "Server Connection",
            TitledBorder. LEFT,
            TitledBorder.TOP,
            new Font("Arial", Font.BOLD, 12),
            new Color(70, 130, 180)
        ));
        
        // Input panel
        JPanel inputPanel = new JPanel(new FlowLayout(FlowLayout.LEFT, 10, 5));
        inputPanel.add(new JLabel("Host:"));
        inputPanel.add(hostField);
        inputPanel.add(new JLabel("Port:"));
        inputPanel.add(portField);
        
        // Buttons panel
        JPanel buttonsPanel = new JPanel(new FlowLayout(FlowLayout.RIGHT, 10, 5));
        buttonsPanel.add(connectButton);
        buttonsPanel. add(disconnectButton);
        
        panel.add(inputPanel, BorderLayout.WEST);
        panel.add(buttonsPanel, BorderLayout. EAST);
        
        return panel;
    }
    
    private JPanel createToolsPanel() {
        JPanel panel = new JPanel();
        panel.setLayout(new BoxLayout(panel, BoxLayout.Y_AXIS));
        panel.setBorder(BorderFactory.createTitledBorder(
            BorderFactory.createLineBorder(new Color(255, 140, 0), 2),
            "Network Tools",
            TitledBorder.LEFT,
            TitledBorder.TOP,
            new Font("Arial", Font. BOLD, 12),
            new Color(255, 140, 0)
        ));
        
        panel.add(Box.createVerticalStrut(20));
        panel.add(createCenteredButton(pingButton));
        panel.add(Box.createVerticalStrut(15));
        panel.add(createCenteredButton(dnsButton));
        panel.add(Box.createVerticalStrut(15));
        panel.add(createCenteredButton(scanButton));
        panel.add(Box. createVerticalStrut(15));
        panel.add(createCenteredButton(tracertButton));
        panel.add(Box.createVerticalGlue());
        
        return panel;
    }
    
    private JPanel createCenteredButton(JButton button) {
        JPanel panel = new JPanel(new FlowLayout(FlowLayout.CENTER));
        panel.add(button);
        return panel;
    }
    
    private JPanel createResultPanel() {
        JPanel panel = new JPanel(new BorderLayout(5, 5));
        panel. setBorder(BorderFactory.createTitledBorder(
            BorderFactory.createLineBorder(new Color(106, 90, 205), 2),
            "Results",
            TitledBorder.LEFT,
            TitledBorder.TOP,
            new Font("Arial", Font.BOLD, 12),
            new Color(106, 90, 205)
        ));
        
        panel.add(scrollPane, BorderLayout.CENTER);
        
        // Clear button at bottom of result panel
        JPanel buttonPanel = new JPanel(new FlowLayout(FlowLayout.RIGHT));
        buttonPanel.add(clearButton);
        panel.add(buttonPanel, BorderLayout. SOUTH);
        
        return panel;
    }
    
    private JPanel createStatusPanel() {
        JPanel panel = new JPanel(new BorderLayout(10, 5));
        panel. setBorder(new EmptyBorder(5, 0, 0, 0));
        
        JPanel infoPanel = new JPanel(new FlowLayout(FlowLayout. LEFT, 10, 0));
        infoPanel.add(statusLabel);
        
        panel. add(infoPanel, BorderLayout.WEST);
        
        return panel;
    }
    
    private void setupListeners() {
        // Connect button
        connectButton.addActionListener(e -> connectToServer());
        
        // Disconnect button
        disconnectButton.addActionListener(e -> disconnectFromServer());
        
        // Clear button
        clearButton.addActionListener(e -> {
            resultArea.setText("");
            appendResult("[INFO] Results cleared\n\n");
        });
        
        // Tool buttons
        pingButton.addActionListener(e -> showPingDialog());
        dnsButton.addActionListener(e -> showDNSDialog());
        scanButton. addActionListener(e -> executeNetworkScan());
        tracertButton.addActionListener(e -> showTracertDialog());
        
        // Window closing
        addWindowListener(new WindowAdapter() {
            @Override
            public void windowClosing(WindowEvent e) {
                if (controller. isConnected()) {
                    int choice = JOptionPane.showConfirmDialog(
                        ClientGUI.this,
                        "You are connected to server. Disconnect and exit?",
                        "Confirm Exit",
                        JOptionPane. YES_NO_OPTION
                    );
                    if (choice == JOptionPane.YES_OPTION) {
                        controller.disconnect();
                        System. exit(0);
                    } else {
                        setDefaultCloseOperation(JFrame. DO_NOTHING_ON_CLOSE);
                        return;
                    }
                }
                System.exit(0);
            }
        });
    }
    
    private void connectToServer() {
        String host = hostField.getText(). trim();
        String portStr = portField.getText().trim();
        
        if (host.isEmpty() || portStr.isEmpty()) {
            JOptionPane. showMessageDialog(this,
                "Please enter host and port! ",
                "Error",
                JOptionPane.ERROR_MESSAGE);
            return;
        }
        
        try {
            int port = Integer.parseInt(portStr);
            
            if (port < 1024 || port > 65535) {
                JOptionPane.showMessageDialog(this,
                    "Port must be between 1024 and 65535!",
                    "Error",
                    JOptionPane.ERROR_MESSAGE);
                return;
            }
            
            controller.updateServerSettings(host, port);
            
            appendResult("╔════════════════════════════════════════════════════════╗\n");
            appendResult("║                 Connecting to Server                   ║\n");
            appendResult("╚════════════════════════════════════════════════════════╝\n");
            
            if (controller.connect()) {
                updateConnectionStatus(true);
                appendResult("Connected successfully!\n\n");
            } else {
                JOptionPane.showMessageDialog(this,
                    "Failed to connect to server!\nMake sure the server is running.",
                    "Connection Error",
                    JOptionPane.ERROR_MESSAGE);
                appendResult("Connection failed!\n\n");
            }
            
        } catch (NumberFormatException ex) {
            JOptionPane. showMessageDialog(this,
                "Invalid port number!",
                "Error",
                JOptionPane.ERROR_MESSAGE);
        }
    }
    
    private void disconnectFromServer() {
        controller.disconnect();
        updateConnectionStatus(false);
        
        appendResult("╔════════════════════════════════════════════════════════╗\n");
        appendResult("║                     Disconnected                       ║\n");
        appendResult("╚════════════════════════════════════════════════════════╝\n\n");
    }
    
    private void updateConnectionStatus(boolean connected) {
        if (connected) {
            statusLabel.setText("Status: Connected to " + hostField.getText() + ":" + portField.getText());
            statusLabel.setForeground(new Color(60, 179, 113));
            connectButton.setEnabled(false);
            disconnectButton.setEnabled(true);
            hostField.setEnabled(false);
            portField. setEnabled(false);
            
            pingButton.setEnabled(true);
            dnsButton.setEnabled(true);
            scanButton.setEnabled(true);
            tracertButton.setEnabled(true);
        } else {
            statusLabel.setText("Status: Disconnected");
            statusLabel. setForeground(Color.RED);
            connectButton.setEnabled(true);
            disconnectButton.setEnabled(false);
            hostField.setEnabled(true);
            portField.setEnabled(true);
            
            pingButton.setEnabled(false);
            dnsButton.setEnabled(false);
            scanButton.setEnabled(false);
            tracertButton.setEnabled(false);
        }
    }
    
    private void appendResult(String text) {
        SwingUtilities.invokeLater(() -> {
            resultArea. append(text);
            resultArea.setCaretPosition(resultArea.getDocument().getLength());
        });
    }
    
    private void showPingDialog() {
        JPanel panel = new JPanel(new GridLayout(2, 2, 10, 10));
        panel.setBorder(new EmptyBorder(10, 10, 10, 10));
        
        JTextField targetField = new JTextField("8.8.8.8");
        targetField.setFont(new Font("Arial", Font.PLAIN, 12));
        
        panel.add(new JLabel("Target Host/IP:"));
        panel.add(targetField);
        
        int result = JOptionPane.showConfirmDialog(this, panel, "Ping Tool", 
            JOptionPane.OK_CANCEL_OPTION, JOptionPane.PLAIN_MESSAGE);
        
        if (result == JOptionPane.OK_OPTION) {
            String target = targetField.getText().trim();
            if (! target.isEmpty()) {
                executePing(target, 4, false);
            }
        }
    }
    
    private void executePing(String target, int count, boolean recordRoute) {
        appendResult("╔════════════════════════════════════════════════════════╗\n");
        appendResult("║                       PING TOOL                        ║\n");
        appendResult("╚════════════════════════════════════════════════════════╝\n");
        appendResult("Target: " + target + "\n");
        appendResult("Executing...\n");
        
        new Thread(() -> {
            String result = controller.executePing(target, count, recordRoute);
            appendResult(result + "\n");
            appendResult("════════════════════════════════════════════════════════\n\n");
        }).start();
    }
    
    private void showDNSDialog() {
        JPanel panel = new JPanel(new GridLayout(2, 2, 10, 10));
        panel.setBorder(new EmptyBorder(10, 10, 10, 10));
        
        JTextField hostnameField = new JTextField("google.com");
        hostnameField.setFont(new Font("Arial", Font.PLAIN, 12));
        
        String[] types = {"A (IPv4)", "NS (Name Server)", "CNAME (Alias)", 
                         "SOA (Authority)", "PTR (Reverse)", "MX (Mail)"};
        JComboBox<String> typeCombo = new JComboBox<>(types);
        typeCombo.setFont(new Font("Arial", Font.PLAIN, 12));
        
        panel.add(new JLabel("Hostname:"));
        panel.add(hostnameField);
        panel. add(new JLabel("Query Type:"));
        panel.add(typeCombo);
        
        int result = JOptionPane. showConfirmDialog(this, panel, "DNS Lookup Tool", 
            JOptionPane.OK_CANCEL_OPTION, JOptionPane.PLAIN_MESSAGE);
        
        if (result == JOptionPane.OK_OPTION) {
            String hostname = hostnameField.getText().trim();
            if (!hostname.isEmpty()) {
                int typeIndex = typeCombo.getSelectedIndex();
                int[] typeCodes = {1, 2, 5, 6, 12, 15};
                executeDNS(hostname, typeCodes[typeIndex]);
            }
        }
    }
    
    private void executeDNS(String hostname, int queryType) {
        appendResult("╔════════════════════════════════════════════════════════╗\n");
        appendResult("║                    DNS LOOKUP TOOL                     ║\n");
        appendResult("╚════════════════════════════════════════════════════════╝\n");
        appendResult("Hostname: " + hostname + "\n");
        appendResult("Executing...\n");
        
        new Thread(() -> {
            String result = controller.executeDNSLookup(hostname, queryType);
            appendResult(result + "\n");
            appendResult("════════════════════════════════════════════════════════\n\n");
        }).start();
    }
    
    private void executeNetworkScan() {
        int choice = JOptionPane.showConfirmDialog(this,
            "Network scan may take several minutes.\nContinue?",
            "Network Scan",
            JOptionPane.YES_NO_OPTION);
            
        if (choice != JOptionPane.YES_OPTION) {
            return;
        }
        
        appendResult("╔════════════════════════════════════════════════════════╗\n");
        appendResult("║                    NETWORK SCAN TOOL                   ║\n");
        appendResult("╚════════════════════════════════════════════════════════╝\n");
        appendResult("Scanning local network...\n");
        appendResult("This may take a few minutes...\n");
        
        new Thread(() -> {
            String result = controller.executeNetworkScan();
            appendResult(result + "\n");
            appendResult("════════════════════════════════════════════════════════\n\n");
        }).start();
    }
    
    private void showTracertDialog() {
        JPanel panel = new JPanel(new GridLayout(1, 2, 10, 10));
        panel.setBorder(new EmptyBorder(10, 10, 10, 10));
        
        JTextField targetField = new JTextField("8.8.8.8");
        targetField.setFont(new Font("Arial", Font.PLAIN, 12));
        
        panel.add(new JLabel("Target Host/IP:"));
        panel.add(targetField);
        
        int result = JOptionPane.showConfirmDialog(this, panel, "Traceroute Tool", 
            JOptionPane. OK_CANCEL_OPTION, JOptionPane.PLAIN_MESSAGE);
        
        if (result == JOptionPane.OK_OPTION) {
            String target = targetField.getText().trim();
            if (!target.isEmpty()) {
                executeTracert(target);
            }
        }
    }
    
    private void executeTracert(String target) {
        appendResult("╔════════════════════════════════════════════════════════╗\n");
        appendResult("║                    TRACEROUTE TOOL                     ║\n");
        appendResult("╚════════════════════════════════════════════════════════╝\n");
        appendResult("Target: " + target + "\n");
        appendResult("Tracing route...\n");
        
        new Thread(() -> {
            String result = controller.executeTraceroute(target);
            appendResult(result + "\n");
            appendResult("════════════════════════════════════════════════════════\n\n");
        }).start();
    }
}