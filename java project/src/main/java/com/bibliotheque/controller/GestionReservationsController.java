package com.bibliotheque.controller;

import com.bibliotheque.dao.LivreDAO;
import com.bibliotheque.dao.ReservationDAO;
import com.bibliotheque.dao.UtilisateurDAO;
import com.bibliotheque.model.Livre;
import com.bibliotheque.model.Reservation;
import com.bibliotheque.model.Utilisateur;
import javafx.collections.FXCollections;
import javafx.collections.ObservableList;
import javafx.fxml.FXML;
import javafx.scene.control.*;
import javafx.scene.control.cell.PropertyValueFactory;

import java.sql.SQLException;
import java.time.LocalDate;
import java.time.format.DateTimeFormatter;

public class GestionReservationsController {

    @FXML
    private ComboBox<Utilisateur> champUtilisateur;
    @FXML
    private ComboBox<Livre> champLivre;
    @FXML
    private TableView<Reservation> tableauReservations;
    @FXML
    private TableColumn<Reservation, Integer> colonneId;
    @FXML
    private TableColumn<Reservation, String> colonneUtilisateur;
    @FXML
    private TableColumn<Reservation, String> colonneLivre;
    @FXML
    private TableColumn<Reservation, String> colonneDateReservation;
    @FXML
    private TableColumn<Reservation, String> colonneDateExpiration;
    @FXML
    private TableColumn<Reservation, String> colonneStatut;

    private ReservationDAO reservationDAO;
    private UtilisateurDAO utilisateurDAO;
    private LivreDAO livreDAO;
    private ObservableList<Reservation> listeReservations;
    private ObservableList<Utilisateur> listeUtilisateurs;
    private ObservableList<Livre> listeLivres;

    @FXML
    public void initialize() {
        reservationDAO = new ReservationDAO();
        utilisateurDAO = new UtilisateurDAO();
        livreDAO = new LivreDAO();

        listeReservations = FXCollections.observableArrayList();
        listeUtilisateurs = FXCollections.observableArrayList();
        listeLivres = FXCollections.observableArrayList();

        configurerTableau();
        chargerDonnees();
    }

    private void configurerTableau() {
        DateTimeFormatter formatter = DateTimeFormatter.ofPattern("dd/MM/yyyy");

        colonneId.setCellValueFactory(new PropertyValueFactory<>("idReservation"));
        colonneUtilisateur.setCellValueFactory(cellData -> {
            try {
                Utilisateur u = utilisateurDAO.trouverParId(cellData.getValue().getIdUtilisateur());
                return new javafx.beans.property.SimpleStringProperty(u != null ? u.getNomComplet() : "");
            } catch (SQLException e) {
                return new javafx.beans.property.SimpleStringProperty("");
            }
        });
        colonneLivre.setCellValueFactory(cellData -> {
            try {
                Livre l = livreDAO.trouverParId(cellData.getValue().getIdLivre());
                return new javafx.beans.property.SimpleStringProperty(l != null ? l.getTitre() : "");
            } catch (SQLException e) {
                return new javafx.beans.property.SimpleStringProperty("");
            }
        });
        colonneDateReservation.setCellValueFactory(cellData -> {
            LocalDate date = cellData.getValue().getDateReservation();
            return new javafx.beans.property.SimpleStringProperty(date != null ? date.format(formatter) : "");
        });
        colonneDateExpiration.setCellValueFactory(cellData -> {
            LocalDate date = cellData.getValue().getDateExpiration();
            return new javafx.beans.property.SimpleStringProperty(date != null ? date.format(formatter) : "");
        });
        colonneStatut.setCellValueFactory(cellData -> {
            Reservation.StatutReservation statut = cellData.getValue().getStatut();
            return new javafx.beans.property.SimpleStringProperty(statut != null ? statut.getValeur() : "");
        });

        tableauReservations.setItems(listeReservations);
    }

    private void chargerDonnees() {
        try {
            listeUtilisateurs.setAll(utilisateurDAO.lister());
            listeLivres.setAll(livreDAO.lister());
            champUtilisateur.setItems(listeUtilisateurs);
            champLivre.setItems(listeLivres);
            
            actualiserListe();
        } catch (SQLException e) {
            afficherErreur("Erreur lors du chargement : " + e.getMessage());
        }
    }

    @FXML
    private void creerReservation() {
        Utilisateur utilisateur = champUtilisateur.getValue();
        Livre livre = champLivre.getValue();

        if (utilisateur == null) {
            afficherErreur("Veuillez sélectionner un utilisateur.");
            return;
        }

        if (livre == null) {
            afficherErreur("Veuillez sélectionner un livre.");
            return;
        }

        try {
            Reservation reservation = new Reservation();
            reservation.setIdUtilisateur(utilisateur.getIdUtilisateur());
            reservation.setIdLivre(livre.getIdLivre());
            reservation.setDateReservation(LocalDate.now());
            reservation.setDateExpiration(LocalDate.now().plusDays(7)); // 7 jours pour récupérer
            reservation.setStatut(Reservation.StatutReservation.EN_ATTENTE);

            reservationDAO.ajouter(reservation);
            afficherSucces("Réservation créée avec succès !");
            reinitialiserFormulaire();
            actualiserListe();
        } catch (SQLException e) {
            afficherErreur("Erreur lors de la création : " + e.getMessage());
        }
    }

    @FXML
    private void confirmerReservation() {
        Reservation reservation = tableauReservations.getSelectionModel().getSelectedItem();
        if (reservation == null) {
            afficherErreur("Veuillez sélectionner une réservation.");
            return;
        }

        try {
            reservationDAO.confirmer(reservation.getIdReservation());
            afficherSucces("Réservation confirmée !");
            actualiserListe();
        } catch (SQLException e) {
            afficherErreur("Erreur lors de la confirmation : " + e.getMessage());
        }
    }

    @FXML
    private void annulerReservation() {
        Reservation reservation = tableauReservations.getSelectionModel().getSelectedItem();
        if (reservation == null) {
            afficherErreur("Veuillez sélectionner une réservation.");
            return;
        }

        try {
            reservationDAO.annuler(reservation.getIdReservation());
            afficherSucces("Réservation annulée !");
            actualiserListe();
        } catch (SQLException e) {
            afficherErreur("Erreur lors de l'annulation : " + e.getMessage());
        }
    }

    @FXML
    private void actualiserListe() {
        try {
            reservationDAO.mettreAJourStatutExpirees();
            listeReservations.setAll(reservationDAO.lister());
        } catch (SQLException e) {
            afficherErreur("Erreur lors du chargement : " + e.getMessage());
        }
    }

    private void reinitialiserFormulaire() {
        champUtilisateur.setValue(null);
        champLivre.setValue(null);
    }

    private void afficherErreur(String message) {
        Alert alert = new Alert(Alert.AlertType.ERROR);
        alert.setTitle("Erreur");
        alert.setHeaderText(null);
        alert.setContentText(message);
        alert.showAndWait();
    }

    private void afficherSucces(String message) {
        Alert alert = new Alert(Alert.AlertType.INFORMATION);
        alert.setTitle("Succès");
        alert.setHeaderText(null);
        alert.setContentText(message);
        alert.showAndWait();
    }
}

