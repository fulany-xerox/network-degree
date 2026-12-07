package com.bibliotheque.dao;

import com.bibliotheque.database.DatabaseManager;
import com.bibliotheque.model.Reservation;

import java.sql.*;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;

public class ReservationDAO {

    public ReservationDAO() {

        creerTableSiNecessaire();
    }

    private void creerTableSiNecessaire() {
        try (Connection conn = DatabaseManager.getInstance().getConnection()) {

            String checkTable = "SHOW TABLES LIKE 'reservations'";
            boolean tableExiste = false;
            
            try (Statement stmt = conn.createStatement();
                 ResultSet rs = stmt.executeQuery(checkTable)) {
                tableExiste = rs.next();
            }
            
            if (!tableExiste) {

                String createTable = "CREATE TABLE IF NOT EXISTS reservations (" +
                    "id_reservation INT AUTO_INCREMENT PRIMARY KEY, " +
                    "id_utilisateur INT NOT NULL, " +
                    "id_livre INT NOT NULL, " +
                    "date_reservation DATE NOT NULL, " +
                    "date_expiration DATE NULL, " +
                    "statut ENUM('en_attente', 'confirmee', 'annulee', 'expiree') DEFAULT 'en_attente', " +
                    "FOREIGN KEY (id_utilisateur) REFERENCES utilisateurs(id_utilisateur) ON DELETE CASCADE, " +
                    "FOREIGN KEY (id_livre) REFERENCES livres(id_livre) ON DELETE CASCADE, " +
                    "INDEX idx_utilisateur_reservation (id_utilisateur), " +
                    "INDEX idx_livre_reservation (id_livre), " +
                    "INDEX idx_statut_reservation (statut))";
                
                try (Statement stmt = conn.createStatement()) {
                    stmt.executeUpdate(createTable);
                    System.out.println("Table 'reservations' créée automatiquement.");
                } catch (SQLException e) {

                    if (e.getMessage().contains("FOREIGN KEY")) {
                        String createTableSansFK = "CREATE TABLE IF NOT EXISTS reservations (" +
                            "id_reservation INT AUTO_INCREMENT PRIMARY KEY, " +
                            "id_utilisateur INT NOT NULL, " +
                            "id_livre INT NOT NULL, " +
                            "date_reservation DATE NOT NULL, " +
                            "date_expiration DATE NULL, " +
                            "statut ENUM('en_attente', 'confirmee', 'annulee', 'expiree') DEFAULT 'en_attente', " +
                            "INDEX idx_utilisateur_reservation (id_utilisateur), " +
                            "INDEX idx_livre_reservation (id_livre), " +
                            "INDEX idx_statut_reservation (statut))";
                        
                        try (Statement stmt2 = conn.createStatement()) {
                            stmt2.executeUpdate(createTableSansFK);
                            System.out.println("Table 'reservations' créée sans contraintes de clés étrangères.");
                        }
                    } else {
                        throw e;
                    }
                }
            }
        } catch (SQLException e) {
            System.err.println("Erreur lors de la création de la table 'reservations': " + e.getMessage());

        }
    }

    public void ajouter(Reservation reservation) throws SQLException {
        String sql = "INSERT INTO reservations (id_utilisateur, id_livre, date_reservation, date_expiration, statut) VALUES (?, ?, ?, ?, ?)";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setInt(1, reservation.getIdUtilisateur());
            stmt.setInt(2, reservation.getIdLivre());
            stmt.setDate(3, Date.valueOf(reservation.getDateReservation()));
            if (reservation.getDateExpiration() != null) {
                stmt.setDate(4, Date.valueOf(reservation.getDateExpiration()));
            } else {
                stmt.setDate(4, Date.valueOf(LocalDate.now().plusDays(7))); // Expiration après 7 jours
            }
            stmt.setString(5, reservation.getStatut().getValeur());
            stmt.executeUpdate();
        }
    }

    public List<Reservation> lister() throws SQLException {
        List<Reservation> reservations = new ArrayList<>();
        String sql = "SELECT * FROM reservations ORDER BY date_reservation DESC";
        
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             Statement stmt = conn.createStatement();
             ResultSet rs = stmt.executeQuery(sql)) {
            
            while (rs.next()) {
                reservations.add(creerReservation(rs));
            }
        }
        return reservations;
    }

    public List<Reservation> listerParUtilisateur(int idUtilisateur) throws SQLException {
        List<Reservation> reservations = new ArrayList<>();
        String sql = "SELECT * FROM reservations WHERE id_utilisateur = ? ORDER BY date_reservation DESC";
        
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setInt(1, idUtilisateur);
            try (ResultSet rs = stmt.executeQuery()) {
                while (rs.next()) {
                    reservations.add(creerReservation(rs));
                }
            }
        }
        return reservations;
    }

    public List<Reservation> listerEnAttente() throws SQLException {
        List<Reservation> reservations = new ArrayList<>();
        String sql = "SELECT * FROM reservations WHERE statut = 'en_attente' ORDER BY date_reservation";
        
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             Statement stmt = conn.createStatement();
             ResultSet rs = stmt.executeQuery(sql)) {
            
            while (rs.next()) {
                reservations.add(creerReservation(rs));
            }
        }
        return reservations;
    }

    public void confirmer(int idReservation) throws SQLException {
        String sql = "UPDATE reservations SET statut = 'confirmee' WHERE id_reservation = ?";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setInt(1, idReservation);
            stmt.executeUpdate();
        }
    }

    public void annuler(int idReservation) throws SQLException {
        String sql = "UPDATE reservations SET statut = 'annulee' WHERE id_reservation = ?";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             PreparedStatement stmt = conn.prepareStatement(sql)) {
            
            stmt.setInt(1, idReservation);
            stmt.executeUpdate();
        }
    }

    public void mettreAJourStatutExpirees() throws SQLException {
        String sql = "UPDATE reservations SET statut = 'expiree' WHERE statut = 'en_attente' AND date_expiration < CURDATE()";
        try (Connection conn = DatabaseManager.getInstance().getConnection();
             Statement stmt = conn.createStatement()) {
            
            stmt.executeUpdate(sql);
        }
    }

    private Reservation creerReservation(ResultSet rs) throws SQLException {
        Reservation reservation = new Reservation();
        reservation.setIdReservation(rs.getInt("id_reservation"));
        reservation.setIdUtilisateur(rs.getInt("id_utilisateur"));
        reservation.setIdLivre(rs.getInt("id_livre"));
        
        Date dateReservation = rs.getDate("date_reservation");
        if (dateReservation != null) {
            reservation.setDateReservation(dateReservation.toLocalDate());
        }
        
        Date dateExpiration = rs.getDate("date_expiration");
        if (dateExpiration != null) {
            reservation.setDateExpiration(dateExpiration.toLocalDate());
        }
        
        reservation.setStatut(Reservation.StatutReservation.fromString(rs.getString("statut")));
        
        return reservation;
    }
}

