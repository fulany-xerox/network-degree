package com.bibliotheque.controller;

import com.bibliotheque.database.DatabaseManager;
import javafx.fxml.FXML;
import javafx.fxml.FXMLLoader;
import javafx.scene.Parent;
import javafx.scene.Scene;
import javafx.scene.control.Alert;
import javafx.scene.control.PasswordField;
import javafx.scene.control.TextField;
import javafx.stage.Stage;

import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;

public class AuthentificationController {

    @FXML
    private TextField champUtilisateur;
    @FXML
    private PasswordField champMotDePasse;

    @FXML
    private void connexion() {
        String utilisateur = champUtilisateur.getText().trim();
        String motDePasse = champMotDePasse.getText();

        if (utilisateur.isEmpty() || motDePasse.isEmpty()) {
            afficherErreur("Veuillez remplir tous les champs.");
            return;
        }

        try {
            if (verifierIdentifiants(utilisateur, motDePasse)) {
                ouvrirApplicationPrincipale();
                Stage stage = (Stage) champUtilisateur.getScene().getWindow();
                stage.close();
            } else {
                afficherErreur("Nom d'utilisateur ou mot de passe incorrect.");
            }
        } catch (SQLException e) {
            afficherErreur("Erreur de connexion à la base de données : " + e.getMessage() + 
                          "\n\nVérifiez que la table 'administrateurs' existe dans la base de données.");
            e.printStackTrace();
        } catch (Exception e) {
            afficherErreur("Erreur inattendue : " + e.getMessage());
            e.printStackTrace();
        }
    }

    private boolean verifierIdentifiants(String utilisateur, String motDePasse) throws SQLException {
        creerTableSiNecessaire();
        
        String sql = "SELECT * FROM administrateurs WHERE nom_utilisateur = ? AND mot_de_passe = ?";
        
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setString(1, utilisateur);
            stmt.setString(2, motDePasse);
            
            try (ResultSet rs = stmt.executeQuery()) {
                return rs.next();
            }
        }
    }
    
    private void creerTableSiNecessaire() throws SQLException {
        try (Connection conn = DatabaseManager.getInstance().getConnection()) {

            String checkTable = "SHOW TABLES LIKE 'administrateurs'";
            boolean tableExiste = false;
            
            try (java.sql.Statement stmt = conn.createStatement();
                 java.sql.ResultSet rs = stmt.executeQuery(checkTable)) {
                tableExiste = rs.next();
            }
            
            if (!tableExiste) {
                String createTable = "CREATE TABLE IF NOT EXISTS administrateurs (" +
                    "id_admin INT AUTO_INCREMENT PRIMARY KEY, " +
                    "nom_utilisateur VARCHAR(50) UNIQUE NOT NULL, " +
                    "mot_de_passe VARCHAR(255) NOT NULL, " +
                    "date_creation TIMESTAMP DEFAULT CURRENT_TIMESTAMP)";
                
                try (java.sql.Statement stmt = conn.createStatement()) {
                    stmt.executeUpdate(createTable);
                }

                String insertAdmin = "INSERT INTO administrateurs (nom_utilisateur, mot_de_passe) " +
                    "VALUES ('admin', 'admin123') " +
                    "ON DUPLICATE KEY UPDATE nom_utilisateur=nom_utilisateur";
                
                try (java.sql.Statement stmt = conn.createStatement()) {
                    stmt.executeUpdate(insertAdmin);
                }
            }
        }
    }

    private void ouvrirApplicationPrincipale() {
        try {
            Parent root = FXMLLoader.load(getClass().getResource("/com/bibliotheque/view/MainView.fxml"));
            Stage primaryStage = new Stage();
            primaryStage.setTitle("Système de Gestion de Bibliothèque Universitaire");
            primaryStage.setScene(new Scene(root, 1200, 800));
            primaryStage.show();
        } catch (Exception e) {
            afficherErreur("Erreur lors de l'ouverture de l'application : " + e.getMessage());
        }
    }

    private void afficherErreur(String message) {
        Alert alert = new Alert(Alert.AlertType.ERROR);
        alert.setTitle("Erreur");
        alert.setHeaderText(null);
        alert.setContentText(message);
        alert.showAndWait();
    }
}

