package com.bibliotheque.dao;

import com.bibliotheque.database.DatabaseManager;
import com.bibliotheque.model.Utilisateur;

import java.sql.*;
import java.util.ArrayList;
import java.util.List;

public class UtilisateurDAO {

    public void ajouter(Utilisateur utilisateur) throws SQLException {
        String sql = "INSERT INTO utilisateurs (nom, prenom, matricule, type_utilisateur) VALUES (?, ?, ?, ?)";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setString(1, utilisateur.getNom());
            stmt.setString(2, utilisateur.getPrenom());
            stmt.setString(3, utilisateur.getMatricule());
            stmt.setString(4, utilisateur.getTypeUtilisateur().getValeur());
            stmt.executeUpdate();
        }
    }

    public void modifier(Utilisateur utilisateur) throws SQLException {
        String sql = "UPDATE utilisateurs SET nom = ?, prenom = ?, matricule = ?, type_utilisateur = ? WHERE id_utilisateur = ?";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setString(1, utilisateur.getNom());
            stmt.setString(2, utilisateur.getPrenom());
            stmt.setString(3, utilisateur.getMatricule());
            stmt.setString(4, utilisateur.getTypeUtilisateur().getValeur());
            stmt.setInt(5, utilisateur.getIdUtilisateur());
            stmt.executeUpdate();
        }
    }

    public void supprimer(int idUtilisateur) throws SQLException {
        String sql = "DELETE FROM utilisateurs WHERE id_utilisateur = ?";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setInt(1, idUtilisateur);
            stmt.executeUpdate();
        }
    }

    public List<Utilisateur> lister() throws SQLException {
        List<Utilisateur> utilisateurs = new ArrayList<>();
        String sql = "SELECT * FROM utilisateurs ORDER BY nom, prenom";
        
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             Statement stmt = conn.createStatement();
             ResultSet rs = stmt.executeQuery(sql)) {
            
            while (rs.next()) {
                utilisateurs.add(creerUtilisateur(rs));
            }
        }
        return utilisateurs;
    }

    public Utilisateur trouverParId(int id) throws SQLException {
        String sql = "SELECT * FROM utilisateurs WHERE id_utilisateur = ?";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setInt(1, id);
            try (ResultSet rs = stmt.executeQuery()) {
                if (rs.next()) {
                    return creerUtilisateur(rs);
                }
            }
        }
        return null;
    }

    public List<Utilisateur> rechercher(String critere) throws SQLException {
        List<Utilisateur> utilisateurs = new ArrayList<>();
        String sql = "SELECT * FROM utilisateurs WHERE nom LIKE ? OR prenom LIKE ? OR matricule LIKE ? ORDER BY nom, prenom";
        
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            String recherche = "%" + critere + "%";
            stmt.setString(1, recherche);
            stmt.setString(2, recherche);
            stmt.setString(3, recherche);
            
            try (ResultSet rs = stmt.executeQuery()) {
                while (rs.next()) {
                    utilisateurs.add(creerUtilisateur(rs));
                }
            }
        }
        return utilisateurs;
    }

    public boolean matriculeExiste(String matricule) throws SQLException {
        String sql = "SELECT COUNT(*) FROM utilisateurs WHERE matricule = ?";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setString(1, matricule);
            try (ResultSet rs = stmt.executeQuery()) {
                if (rs.next()) {
                    return rs.getInt(1) > 0;
                }
            }
        }
        return false;
    }

    public int compterEmpruntsActifs(int idUtilisateur) throws SQLException {
        String sql = "SELECT COUNT(*) FROM emprunts WHERE id_utilisateur = ? AND statut = 'en_cours'";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setInt(1, idUtilisateur);
            try (ResultSet rs = stmt.executeQuery()) {
                if (rs.next()) {
                    return rs.getInt(1);
                }
            }
        }
        return 0;
    }

    private Utilisateur creerUtilisateur(ResultSet rs) throws SQLException {
        Utilisateur utilisateur = new Utilisateur();
        utilisateur.setIdUtilisateur(rs.getInt("id_utilisateur"));
        utilisateur.setNom(rs.getString("nom"));
        utilisateur.setPrenom(rs.getString("prenom"));
        utilisateur.setMatricule(rs.getString("matricule"));
        utilisateur.setTypeUtilisateur(Utilisateur.TypeUtilisateur.fromString(rs.getString("type_utilisateur")));
        return utilisateur;
    }
}

