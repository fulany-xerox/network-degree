package com.bibliotheque.controller;

import com.bibliotheque.dao.LivreDAO;
import com.bibliotheque.model.Livre;
import javafx.collections.FXCollections;
import javafx.collections.ObservableList;
import javafx.fxml.FXML;
import javafx.scene.control.*;
import javafx.scene.control.cell.PropertyValueFactory;

import java.sql.SQLException;

public class GestionLivresController {

    @FXML
    private TextField champTitre;
    @FXML
    private TextField champAuteur;
    @FXML
    private TextField champIsbn;
    @FXML
    private Spinner<Integer> champQuantite;
    @FXML
    private TextField champRecherche;
    @FXML
    private TableView<Livre> tableauLivres;
    @FXML
    private TableColumn<Livre, Integer> colonneId;
    @FXML
    private TableColumn<Livre, String> colonneTitre;
    @FXML
    private TableColumn<Livre, String> colonneAuteur;
    @FXML
    private TableColumn<Livre, String> colonneIsbn;
    @FXML
    private TableColumn<Livre, Integer> colonneQuantiteTotale;
    @FXML
    private TableColumn<Livre, Integer> colonneQuantiteDisponible;

    private LivreDAO livreDAO;
    private ObservableList<Livre> listeLivres;
    private Livre livreSelectionne;

    @FXML
    public void initialize() {
        livreDAO = new LivreDAO();
        listeLivres = FXCollections.observableArrayList();


        SpinnerValueFactory<Integer> valueFactory = new SpinnerValueFactory.IntegerSpinnerValueFactory(1, 100, 1);
        champQuantite.setValueFactory(valueFactory);


        colonneId.setCellValueFactory(new PropertyValueFactory<>("idLivre"));
        colonneTitre.setCellValueFactory(new PropertyValueFactory<>("titre"));
        colonneAuteur.setCellValueFactory(new PropertyValueFactory<>("auteur"));
        colonneIsbn.setCellValueFactory(new PropertyValueFactory<>("isbn"));
        colonneQuantiteTotale.setCellValueFactory(new PropertyValueFactory<>("quantiteTotale"));
        colonneQuantiteDisponible.setCellValueFactory(new PropertyValueFactory<>("quantiteDisponible"));

        tableauLivres.setItems(listeLivres);
        tableauLivres.getSelectionModel().selectedItemProperty().addListener(
            (obs, oldSelection, newSelection) -> {
                livreSelectionne = newSelection;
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

            if (livreDAO.isbnExiste(champIsbn.getText().trim())) {
                afficherErreur("L'ISBN existe déjà !");
                return;
            }

            Livre livre = creerLivreDepuisFormulaire();
            livreDAO.ajouter(livre);
            afficherSucces("Livre ajouté avec succès !");
            reinitialiserFormulaire();
            actualiserListe();
        } catch (SQLException e) {
            afficherErreur("Erreur lors de l'ajout : " + e.getMessage());
        }
    }

    @FXML
    private void modifier() {
        if (livreSelectionne == null) {
            afficherErreur("Veuillez sélectionner un livre à modifier.");
            return;
        }

        try {
            if (!validerFormulaire()) {
                return;
            }

            String nouvelIsbn = champIsbn.getText().trim();
            if (!nouvelIsbn.equals(livreSelectionne.getIsbn()) && livreDAO.isbnExiste(nouvelIsbn)) {
                afficherErreur("L'ISBN existe déjà !");
                return;
            }

            Livre livre = creerLivreDepuisFormulaire();
            livre.setIdLivre(livreSelectionne.getIdLivre());
            livre.setQuantiteDisponible(livreSelectionne.getQuantiteDisponible());
            
            // Ajuster la quantité disponible si la quantité totale change
            int difference = livre.getQuantiteTotale() - livreSelectionne.getQuantiteTotale();
            livre.setQuantiteDisponible(livre.getQuantiteDisponible() + difference);
            
            if (livre.getQuantiteDisponible() < 0) {
                livre.setQuantiteDisponible(0);
            }

            livreDAO.modifier(livre);
            afficherSucces("Livre modifié avec succès !");
            reinitialiserFormulaire();
            actualiserListe();
        } catch (SQLException e) {
            afficherErreur("Erreur lors de la modification : " + e.getMessage());
        }
    }

    @FXML
    private void supprimer() {
        if (livreSelectionne == null) {
            afficherErreur("Veuillez sélectionner un livre à supprimer.");
            return;
        }

        try {
            Alert confirm = new Alert(Alert.AlertType.CONFIRMATION);
            confirm.setTitle("Confirmation");
            confirm.setHeaderText("Supprimer le livre");
            confirm.setContentText("Êtes-vous sûr de vouloir supprimer " + livreSelectionne.getTitre() + " ?");

            if (confirm.showAndWait().get() == ButtonType.OK) {
                livreDAO.supprimer(livreSelectionne.getIdLivre());
                afficherSucces("Livre supprimé avec succès !");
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
                listeLivres.setAll(livreDAO.rechercher(critere));
            }
        } catch (SQLException e) {
            afficherErreur("Erreur lors de la recherche : " + e.getMessage());
        }
    }

    @FXML
    private void consulterDisponibilite() {
        if (livreSelectionne == null) {
            afficherErreur("Veuillez sélectionner un livre.");
            return;
        }

        String message = "Livre: " + livreSelectionne.getTitre() + "\n" +
                        "Quantité totale: " + livreSelectionne.getQuantiteTotale() + "\n" +
                        "Quantité disponible: " + livreSelectionne.getQuantiteDisponible() + "\n" +
                        "Statut: " + (livreSelectionne.estDisponible() ? "Disponible" : "Non disponible");

        Alert alert = new Alert(Alert.AlertType.INFORMATION);
        alert.setTitle("Disponibilité");
        alert.setHeaderText(null);
        alert.setContentText(message);
        alert.showAndWait();
    }

    @FXML
    private void actualiser() {
        actualiserListe();
        reinitialiserFormulaire();
    }

    private void actualiserListe() {
        try {
            listeLivres.setAll(livreDAO.lister());
        } catch (SQLException e) {
            afficherErreur("Erreur lors du chargement : " + e.getMessage());
        }
    }

    private void remplirFormulaire(Livre livre) {
        champTitre.setText(livre.getTitre());
        champAuteur.setText(livre.getAuteur());
        champIsbn.setText(livre.getIsbn());
        champQuantite.getValueFactory().setValue(livre.getQuantiteTotale());
    }

    private void reinitialiserFormulaire() {
        champTitre.clear();
        champAuteur.clear();
        champIsbn.clear();
        champQuantite.getValueFactory().setValue(1);
        livreSelectionne = null;
        tableauLivres.getSelectionModel().clearSelection();
    }

    private Livre creerLivreDepuisFormulaire() {
        Livre livre = new Livre();
        livre.setTitre(champTitre.getText().trim());
        livre.setAuteur(champAuteur.getText().trim());
        livre.setIsbn(champIsbn.getText().trim());
        int quantite = champQuantite.getValue();
        livre.setQuantiteTotale(quantite);
        livre.setQuantiteDisponible(quantite);
        return livre;
    }

    private boolean validerFormulaire() {
        if (champTitre.getText().trim().isEmpty()) {
            afficherErreur("Le titre est requis.");
            return false;
        }
        if (champAuteur.getText().trim().isEmpty()) {
            afficherErreur("L'auteur est requis.");
            return false;
        }
        if (champIsbn.getText().trim().isEmpty()) {
            afficherErreur("L'ISBN est requis.");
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

