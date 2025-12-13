import javax.swing.SwingUtilities;
import javax.swing.UIManager;

import server.view.ServerGUI;

public class ServerMain {
    
	public static void main(String[] args) {
        // Set look and feel
        try {
            UIManager.setLookAndFeel(UIManager.getSystemLookAndFeelClassName());
        } catch (Exception e) {
            e.printStackTrace();
        }
        
        // Create and show GUI
        SwingUtilities.invokeLater(() -> {
            ServerGUI gui = new ServerGUI();
            gui. setVisible(true);
        });
    }
}