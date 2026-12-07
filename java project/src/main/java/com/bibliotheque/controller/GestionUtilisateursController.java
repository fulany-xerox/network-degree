package com.bibliotheque.controller;

import com.bibliotheque.dao.UtilisateurDAO;
import com.bibliotheque.model.Utilisateur;
import javafx.collections.FXCollections;
import javafx.collections.ObservableList;
import javafx.fxml.FXML;
import javafx.scene.control.*;
import javafx.scene.control.cell.PropertyValueFactory;

import java.sql.SQLException;

public class GestionUtilisateursController {

    @FXML
    private TextField champNom;
    @FXML
    private TextField champPrenom;
    @FXML
    private TextField champMatricule;
    @FXML
    private ComboBox<String> champType;
    @FXML
    private TextField champRecherche;
    @FXML
    private TableView<Utilisateur> tableauUtilisateurs;
    @FXML
    private TableColumn<Utilisateur, Integer> colonneId;
    @FXML
    private TableColumn<Utilisateur, String> colonneNom;
    @FXML
    private TableColumn<Utilisateur, String> colonnePrenom;
    @FXML
    private TableColumn<Utilisateur, String> colonneMatricule;
    @FXML
    private TableColumn<Utilisateur, String> colonneType;

    private UtilisateurDAO utilisateurDAO;
    private ObservableList<Utilisateur> listeUtilisateurs;
    private Utilisateur utilisateurSelectionne;

    @FXML
    public void initialize() {
        utilisateurDAO = new UtilisateurDAO();
        listeUtilisateurs = FXCollections.observableArrayList();


        champType.setItems(FXCollections.observableArrayList("etudiant", "enseignant"));


        colonneId.setCellValueFactory(new PropertyValueFactory<>("idUtilisateur"));
        colonneNom.setCellValueFactory(new PropertyValueFactory<>("nom"));
        colonnePrenom.setCellValueFactory(new PropertyValueFactory<>("prenom"));
        colonneMatricule.setCellValueFactory(new PropertyValueFactory<>("matricule"));
        colonneType.setCellValueFactory(cellData -> {
            Utilisateur u = cellData.getValue();
            return new javafx.beans.property.SimpleStringProperty(u.getTypeUtilisateur().getValeur());
        });

        tableauUtilisateurs.setItems(listeUtilisateurs);
        tableauUtilisateurs.getSelectionModel().selectedItemProperty().addListener(
            (obs, oldSelection, newSelection) -> {
                utilisateurSelectionne = newSelection;
                if (newSelection != null) {
                    remplirFormulaire(newSelection);
                }
            }
        );

        actualiserListe();
    }

    @FXML
    private void ajouter() {
        try {
            if (!validerFormulaire()) {
                return;
            }

            if (utilisateurDAO.matriculeExiste(champMatricule.getText().trim())) {
                afficherErreur("Le matricule existe déjà !");
                return;
            }

            Utilisateur utilisateur = creerUtilisateurDepuisFormulaire();
            utilisateurDAO.ajouter(utilisateur);
            afficherSucces("Utilisateur ajouté avec succès !");
            reinitialiserFormulaire();
            actualiserListe();
        } catch (SQLException e) {
            afficherErreur("Erreur lors de l'ajout : " + e.getMessage());
        }
    }

    @FXML
    private void modifier() {
        if (utilisateurSelectionne == null) {
            afficherErreur("Veuillez sélectionner un utilisateur à modifier.");
            return;
        }

        try {
            if (!validerFormulaire()) {
                return;
            }

            String nouveauMatricule = champMatricule.getText().trim();
            if (!nouveauMatricule.equals(utilisateurSelectionne.getMatricule()) && 
                utilisateurDAO.matriculeExiste(nouveauMatricule)) {
                afficherErreur("Le matricule existe déjà !");
                return;
            }

            Utilisateur utilisateur = creerUtilisateurDepuisFormulaire();
            utilisateur.setIdUtilisateur(utilisateurSelectionne.getIdUtilisateur());
            utilisateurDAO.modifier(utilisateur);
            afficherSucces("Utilisateur modifié avec succès !");
            reinitialiserFormulaire();
            actualiserListe();
        } catch (SQLException e) {
            afficherErreur("Erreur lors de la modification : " + e.getMessage());
        }
    }

    @FXML
    private void supprimer() {
        if (utilisateurSelectionne == null) {
            afficherErreur("Veuillez sélectionner un utilisateur à supprimer.");
            return;
        }

        try {

            int nbEmprunts = utilisateurDAO.compterEmpruntsActifs(utilisateurSelectionne.getIdUtilisateur());
            if (nbEmprunts > 0) {
                afficherErreur("Impossible de supprimer : l'utilisateur a " + nbEmprunts + " emprunt(s) actif(s).");
                return;
            }

            Alert confirm = new Alert(Alert.AlertType.CONFIRMATION);
            confirm.setTitle("Confirmation");
            confirm.setHeaderText("Supprimer l'utilisateur");
            confirm.setContentText("Êtes-vous sûr de vouloir supprimer " + utilisateurSelectionne.getNomComplet() + " ?");

            if (confirm.showAndWait().get() == ButtonType.OK) {
                utilisateurDAO.supprimer(utilisateurSelectionne.getIdUtilisateur());
                afficherSucces("Utilisateur supprimé avec succès !");
                reinitialiserFormulaire();
                actualiserListe();
            }
        } catch (SQLException e) {
            afficherErreur("Erreur lors de la suppression : " + e.getMessage());
        }
    }

    @FXML
    private void rechercher() {
        try {
            String critere = champRecherche.getText().trim();
            if (critere.isEmpty()) {
                actualiserListe();
            } else {
                listeUtilisateurs.setAll(utilisateurDAO.rechercher(critere));
            }
        } catch (SQLException e) {
            afficherErreur("Erreur lors de la recherche : " + e.getMessage());
        }
    }

    @FXML
    private void actualiser() {
        actualiserListe();
        reinitialiserFormulaire();
    }

    private void actualiserListe() {
        try {
            listeUtilisateurs.setAll(utilisateurDAO.lister());
        } catch (SQLException e) {
            afficherErreur("Erreur lors du chargement : " + e.getMessage());
        }
    }

    private void remplirFormulaire(Utilisateur utilisateur) {
        champNom.setText(utilisateur.getNom());
        champPrenom.setText(utilisateur.getPrenom());
        champMatricule.setText(utilisateur.getMatricule());
        champType.setValue(utilisateur.getTypeUtilisateur().getValeur());
    }

    private void reinitialiserFormulaire() {
        champNom.clear();
        champPrenom.clear();
        champMatricule.clear();
        champType.setValue(null);
        utilisateurSelectionne = null;
        tableauUtilisateurs.getSelectionModel().clearSelection();
    }

    private Utilisateur creerUtilisateurDepuisFormulaire() {
        Utilisateur utilisateur = new Utilisateur();
        utilisateur.setNom(champNom.getText().trim());
        utilisateur.setPrenom(champPrenom.getText().trim());
        utilisateur.setMatricule(champMatricule.getText().trim());
        utilisateur.setTypeUtilisateur(
            Utilisateur.TypeUtilisateur.fromString(champType.getValue())
        );
        return utilisateur;
    }

    private boolean validerFormulaire() {
        if (champNom.getText().trim().isEmpty()) {
            afficherErreur("Le nom est requis.");
            return false;
        }
        if (champPrenom.getText().trim().isEmpty()) {
            afficherErreur("Le prénom est requis.");
            return false;
        }
        if (champMatricule.getText().trim().isEmpty()) {
            afficherErreur("Le matricule est requis.");
            return false;
        }
        if (champType.getValue() == null) {
            afficherErreur("Le type d'utilisateur est requis.");
            return false;
        }
        return true;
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

