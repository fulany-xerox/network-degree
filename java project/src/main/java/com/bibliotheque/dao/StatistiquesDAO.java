package com.bibliotheque.dao;

import com.bibliotheque.database.DatabaseManager;

import java.sql.Connection;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.sql.Statement;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public class StatistiquesDAO {


    public Map<String, Integer> obtenirStatistiquesGlobales() throws SQLException {
        Map<String, Integer> stats = new HashMap<>();
        
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             Statement stmt = conn.createStatement()) {

            ResultSet rs = stmt.executeQuery("SELECT COUNT(*) FROM livres");
            if (rs.next()) {
                stats.put("totalLivres", rs.getInt(1));
            }
            

            rs = stmt.executeQuery("SELECT COUNT(*) FROM utilisateurs");
            if (rs.next()) {
                stats.put("totalUtilisateurs", rs.getInt(1));
            }
            

            rs = stmt.executeQuery("SELECT COUNT(*) FROM emprunts");
            if (rs.next()) {
                stats.put("totalEmprunts", rs.getInt(1));
            }
            

            rs = stmt.executeQuery("SELECT COUNT(*) FROM emprunts WHERE statut = 'en_cours' OR statut = 'retarde'");
            if (rs.next()) {
                stats.put("empruntsActifs", rs.getInt(1));
            }
            

            rs = stmt.executeQuery("SELECT COUNT(*) FROM emprunts WHERE statut = 'retarde'");
            if (rs.next()) {
                stats.put("empruntsRetard", rs.getInt(1));
            }
            

            rs = stmt.executeQuery("SELECT SUM(quantite_disponible) FROM livres");
            if (rs.next()) {
                stats.put("livresDisponibles", rs.getInt(1));
            }
        }
        
        return stats;
    }


    public List<Map<String, Object>> obtenirLivresPlusEmpruntes(int limite) throws SQLException {
        List<Map<String, Object>> resultats = new ArrayList<>();
        
        String sql = "SELECT l.id_livre, l.titre, l.auteur, COUNT(e.id_emprunt) as nombre_emprunts " +
                    "FROM livres l " +
                    "LEFT JOIN emprunts e ON l.id_livre = e.id_livre " +
                    "GROUP BY l.id_livre, l.titre, l.auteur " +
                    "ORDER BY nombre_emprunts DESC " +
                    "LIMIT " + limite;
        
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             Statement stmt = conn.createStatement();
             ResultSet rs = stmt.executeQuery(sql)) {
            
            while (rs.next()) {
                Map<String, Object> livre = new HashMap<>();
                livre.put("idLivre", rs.getInt("id_livre"));
                livre.put("titre", rs.getString("titre"));
                livre.put("auteur", rs.getString("auteur"));
                livre.put("nombreEmprunts", rs.getInt("nombre_emprunts"));
                resultats.add(livre);
            }
        }
        
        return resultats;
    }


    public List<Map<String, Object>> obtenirUtilisateursPlusActifs(int limite) throws SQLException {
        List<Map<String, Object>> resultats = new ArrayList<>();
        
        String sql = "SELECT u.id_utilisateur, u.nom, u.prenom, u.matricule, u.type_utilisateur, " +
                    "COUNT(e.id_emprunt) as nombre_emprunts " +
                    "FROM utilisateurs u " +
                    "LEFT JOIN emprunts e ON u.id_utilisateur = e.id_utilisateur " +
                    "GROUP BY u.id_utilisateur, u.nom, u.prenom, u.matricule, u.type_utilisateur " +
                    "ORDER BY nombre_emprunts DESC " +
                    "LIMIT " + limite;
        
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             Statement stmt = conn.createStatement();
             ResultSet rs = stmt.executeQuery(sql)) {
            
            while (rs.next()) {
                Map<String, Object> utilisateur = new HashMap<>();
                utilisateur.put("idUtilisateur", rs.getInt("id_utilisateur"));
                utilisateur.put("nom", rs.getString("nom"));
                utilisateur.put("prenom", rs.getString("prenom"));
                utilisateur.put("matricule", rs.getString("matricule"));
                utilisateur.put("typeUtilisateur", rs.getString("type_utilisateur"));
                utilisateur.put("nombreEmprunts", rs.getInt("nombre_emprunts"));
                resultats.add(utilisateur);
            }
        }
        
        return resultats;
    }


    public List<Map<String, Object>> obtenirEmpruntsEnRetard() throws SQLException {
        List<Map<String, Object>> resultats = new ArrayList<>();
        
        String sql = "SELECT e.id_emprunt, u.nom, u.prenom, u.matricule, " +
                    "l.titre, l.isbn, " +
                    "e.date_emprunt, e.date_retour_prevue, " +
                    "DATEDIFF(CURDATE(), e.date_retour_prevue) as jours_retard " +
                    "FROM emprunts e " +
                    "INNER JOIN utilisateurs u ON e.id_utilisateur = u.id_utilisateur " +
                    "INNER JOIN livres l ON e.id_livre = l.id_livre " +
                    "WHERE e.statut = 'retarde' OR (e.statut = 'en_cours' AND e.date_retour_prevue < CURDATE()) " +
                    "ORDER BY jours_retard DESC";
        
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             Statement stmt = conn.createStatement();
             ResultSet rs = stmt.executeQuery(sql)) {
            
            while (rs.next()) {
                Map<String, Object> emprunt = new HashMap<>();
                emprunt.put("idEmprunt", rs.getInt("id_emprunt"));
                emprunt.put("nom", rs.getString("nom"));
                emprunt.put("prenom", rs.getString("prenom"));
                emprunt.put("matricule", rs.getString("matricule"));
                emprunt.put("titre", rs.getString("titre"));
                emprunt.put("isbn", rs.getString("isbn"));
                emprunt.put("dateEmprunt", rs.getDate("date_emprunt"));
                emprunt.put("dateRetourPrevue", rs.getDate("date_retour_prevue"));
                emprunt.put("joursRetard", rs.getInt("jours_retard"));
                resultats.add(emprunt);
            }
        }
        
        return resultats;
    }
}

