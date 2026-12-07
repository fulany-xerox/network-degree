package com.bibliotheque.dao;

import com.bibliotheque.database.DatabaseManager;
import com.bibliotheque.model.Livre;

import java.sql.*;
import java.util.ArrayList;
import java.util.List;

public class LivreDAO {

    public void ajouter(Livre livre) throws SQLException {
        String sql = "INSERT INTO livres (titre, auteur, isbn, quantite_totale, quantite_disponible) VALUES (?, ?, ?, ?, ?)";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setString(1, livre.getTitre());
            stmt.setString(2, livre.getAuteur());
            stmt.setString(3, livre.getIsbn());
            stmt.setInt(4, livre.getQuantiteTotale());
            stmt.setInt(5, livre.getQuantiteDisponible());
            stmt.executeUpdate();
        }
    }

    public void modifier(Livre livre) throws SQLException {
        String sql = "UPDATE livres SET titre = ?, auteur = ?, isbn = ?, quantite_totale = ?, quantite_disponible = ? WHERE id_livre = ?";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setString(1, livre.getTitre());
            stmt.setString(2, livre.getAuteur());
            stmt.setString(3, livre.getIsbn());
            stmt.setInt(4, livre.getQuantiteTotale());
            stmt.setInt(5, livre.getQuantiteDisponible());
            stmt.setInt(6, livre.getIdLivre());
            stmt.executeUpdate();
        }
    }

    public void supprimer(int idLivre) throws SQLException {
        String sql = "DELETE FROM livres WHERE id_livre = ?";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setInt(1, idLivre);
            stmt.executeUpdate();
        }
    }

    public List<Livre> lister() throws SQLException {
        List<Livre> livres = new ArrayList<>();
        String sql = "SELECT * FROM livres ORDER BY titre";
        
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             Statement stmt = conn.createStatement();
             ResultSet rs = stmt.executeQuery(sql)) {
            
            while (rs.next()) {
                livres.add(creerLivre(rs));
            }
        }
        return livres;
    }

    public Livre trouverParId(int id) throws SQLException {
        String sql = "SELECT * FROM livres WHERE id_livre = ?";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setInt(1, id);
            try (ResultSet rs = stmt.executeQuery()) {
                if (rs.next()) {
                    return creerLivre(rs);
                }
            }
        }
        return null;
    }

    public List<Livre> rechercher(String critere) throws SQLException {
        List<Livre> livres = new ArrayList<>();
        String sql = "SELECT * FROM livres WHERE titre LIKE ? OR auteur LIKE ? OR isbn LIKE ? ORDER BY titre";
        
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            String recherche = "%" + critere + "%";
            stmt.setString(1, recherche);
            stmt.setString(2, recherche);
            stmt.setString(3, recherche);
            
            try (ResultSet rs = stmt.executeQuery()) {
                while (rs.next()) {
                    livres.add(creerLivre(rs));
                }
            }
        }
        return livres;
    }

    public boolean isbnExiste(String isbn) throws SQLException {
        String sql = "SELECT COUNT(*) FROM livres WHERE isbn = ?";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setString(1, isbn);
            try (ResultSet rs = stmt.executeQuery()) {
                if (rs.next()) {
                    return rs.getInt(1) > 0;
                }
            }
        }
        return false;
    }

    public void decrementerQuantite(int idLivre) throws SQLException {
        String sql = "UPDATE livres SET quantite_disponible = quantite_disponible - 1 WHERE id_livre = ? AND quantite_disponible > 0";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setInt(1, idLivre);
            stmt.executeUpdate();
        }
    }

    public void incrementerQuantite(int idLivre) throws SQLException {
        String sql = "UPDATE livres SET quantite_disponible = quantite_disponible + 1 WHERE id_livre = ?";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setInt(1, idLivre);
            stmt.executeUpdate();
        }
    }

    private Livre creerLivre(ResultSet rs) throws SQLException {
        Livre livre = new Livre();
        livre.setIdLivre(rs.getInt("id_livre"));
        livre.setTitre(rs.getString("titre"));
        livre.setAuteur(rs.getString("auteur"));
        livre.setIsbn(rs.getString("isbn"));
        livre.setQuantiteTotale(rs.getInt("quantite_totale"));
        livre.setQuantiteDisponible(rs.getInt("quantite_disponible"));
        return livre;
    }
}

