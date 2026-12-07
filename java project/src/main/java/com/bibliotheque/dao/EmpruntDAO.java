package com.bibliotheque.dao;

import com.bibliotheque.database.DatabaseManager;
import com.bibliotheque.model.Emprunt;

import java.sql.*;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;

public class EmpruntDAO {

    public void ajouter(Emprunt emprunt) throws SQLException {
        String sql = "INSERT INTO emprunts (id_utilisateur, id_livre, date_emprunt, date_retour_prevue, statut) VALUES (?, ?, ?, ?, ?)";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setInt(1, emprunt.getIdUtilisateur());
            stmt.setInt(2, emprunt.getIdLivre());
            stmt.setDate(3, Date.valueOf(emprunt.getDateEmprunt()));
            stmt.setDate(4, Date.valueOf(emprunt.getDateRetourPrevue()));
            stmt.setString(5, emprunt.getStatut().getValeur());
            stmt.executeUpdate();
        }
    }

    public void retourner(int idEmprunt, LocalDate dateRetour, double penalite) throws SQLException {
        String sql = "UPDATE emprunts SET date_retour_effective = ?, penalite = ?, statut = 'retourne' WHERE id_emprunt = ?";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setDate(1, Date.valueOf(dateRetour));
            stmt.setDouble(2, penalite);
            stmt.setInt(3, idEmprunt);
            stmt.executeUpdate();
        }
    }

    public List<Emprunt> listerEmpruntsActifs() throws SQLException {
        List<Emprunt> emprunts = new ArrayList<>();
        String sql = "SELECT * FROM emprunts WHERE statut = 'en_cours' OR statut = 'retarde' ORDER BY date_retour_prevue";
        
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             Statement stmt = conn.createStatement();
             ResultSet rs = stmt.executeQuery(sql)) {
            
            while (rs.next()) {
                emprunts.add(creerEmprunt(rs));
            }
        }
        return emprunts;
    }

    public List<Emprunt> listerEmpruntsActifsParUtilisateur(int idUtilisateur) throws SQLException {
        List<Emprunt> emprunts = new ArrayList<>();
        String sql = "SELECT * FROM emprunts WHERE id_utilisateur = ? AND (statut = 'en_cours' OR statut = 'retarde') ORDER BY date_retour_prevue";
        
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setInt(1, idUtilisateur);
            try (ResultSet rs = stmt.executeQuery()) {
                while (rs.next()) {
                    emprunts.add(creerEmprunt(rs));
                }
            }
        }
        return emprunts;
    }

    public List<Emprunt> listerHistorique() throws SQLException {
        List<Emprunt> emprunts = new ArrayList<>();
        String sql = "SELECT * FROM emprunts ORDER BY date_emprunt DESC";
        
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             Statement stmt = conn.createStatement();
             ResultSet rs = stmt.executeQuery(sql)) {
            
            while (rs.next()) {
                emprunts.add(creerEmprunt(rs));
            }
        }
        return emprunts;
    }

    public List<Emprunt> listerHistoriqueParUtilisateur(int idUtilisateur) throws SQLException {
        List<Emprunt> emprunts = new ArrayList<>();
        String sql = "SELECT * FROM emprunts WHERE id_utilisateur = ? ORDER BY date_emprunt DESC";
        
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setInt(1, idUtilisateur);
            try (ResultSet rs = stmt.executeQuery()) {
                while (rs.next()) {
                    emprunts.add(creerEmprunt(rs));
                }
            }
        }
        return emprunts;
    }

    public Emprunt trouverParId(int id) throws SQLException {
        String sql = "SELECT * FROM emprunts WHERE id_emprunt = ?";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setInt(1, id);
            try (ResultSet rs = stmt.executeQuery()) {
                if (rs.next()) {
                    return creerEmprunt(rs);
                }
            }
        }
        return null;
    }

    public void mettreAJourStatutRetard() throws SQLException {
        String sql = "UPDATE emprunts SET statut = 'retarde' WHERE statut = 'en_cours' AND date_retour_prevue < CURDATE()";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             Statement stmt = conn.createStatement()) {
            
            stmt.executeUpdate(sql);
        }
    }

    private Emprunt creerEmprunt(ResultSet rs) throws SQLException {
        Emprunt emprunt = new Emprunt();
        emprunt.setIdEmprunt(rs.getInt("id_emprunt"));
        emprunt.setIdUtilisateur(rs.getInt("id_utilisateur"));
        emprunt.setIdLivre(rs.getInt("id_livre"));
        
        Date dateEmprunt = rs.getDate("date_emprunt");
        if (dateEmprunt != null) {
            emprunt.setDateEmprunt(dateEmprunt.toLocalDate());
        }
        
        Date dateRetourPrevue = rs.getDate("date_retour_prevue");
        if (dateRetourPrevue != null) {
            emprunt.setDateRetourPrevue(dateRetourPrevue.toLocalDate());
        }
        
        Date dateRetourEffective = rs.getDate("date_retour_effective");
        if (dateRetourEffective != null) {
            emprunt.setDateRetourEffective(dateRetourEffective.toLocalDate());
        }
        
        emprunt.setPenalite(rs.getDouble("penalite"));
        emprunt.setStatut(Emprunt.StatutEmprunt.fromString(rs.getString("statut")));
        
        return emprunt;
    }
}

