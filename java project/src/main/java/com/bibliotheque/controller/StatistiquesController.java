package com.bibliotheque.controller;

import com.bibliotheque.dao.StatistiquesDAO;
import javafx.collections.FXCollections;
import javafx.collections.ObservableList;
import javafx.fxml.FXML;
import javafx.scene.chart.BarChart;
import javafx.scene.chart.CategoryAxis;
import javafx.scene.chart.NumberAxis;
import javafx.scene.chart.XYChart;
import javafx.scene.control.*;
import javafx.scene.control.cell.PropertyValueFactory;
import javafx.stage.FileChooser;

import java.io.File;
import java.io.FileWriter;
import java.io.IOException;
import java.sql.SQLException;
import java.time.format.DateTimeFormatter;
import java.util.List;
import java.util.Map;

public class StatistiquesController {

    @FXML
    private Label labelTotalLivres;
    @FXML
    private Label labelTotalUtilisateurs;
    @FXML
    private Label labelTotalEmprunts;
    @FXML
    private Label labelEmpruntsActifs;
    @FXML
    private Label labelEmpruntsRetard;
    @FXML
    private Label labelLivresDisponibles;

    @FXML
    private TableView<Map<String, Object>> tableauLivresPlusEmpruntes;
    @FXML
    private TableColumn<Map<String, Object>, String> colonneTitreLivre;
    @FXML
    private TableColumn<Map<String, Object>, String> colonneAuteurLivre;
    @FXML
    private TableColumn<Map<String, Object>, Integer> colonneNbEmprunts;

    @FXML
    private TableView<Map<String, Object>> tableauUtilisateursActifs;
    @FXML
    private TableColumn<Map<String, Object>, String> colonneNomUtilisateur;
    @FXML
    private TableColumn<Map<String, Object>, String> colonneMatriculeUtilisateur;
    @FXML
    private TableColumn<Map<String, Object>, String> colonneTypeUtilisateur;
    @FXML
    private TableColumn<Map<String, Object>, Integer> colonneNbEmpruntsUtilisateur;

    @FXML
    private TableView<Map<String, Object>> tableauEmpruntsRetard;
    @FXML
    private TableColumn<Map<String, Object>, String> colonneNomRetard;
    @FXML
    private TableColumn<Map<String, Object>, String> colonneTitreRetard;
    @FXML
    private TableColumn<Map<String, Object>, String> colonneDateRetourPrevueRetard;
    @FXML
    private TableColumn<Map<String, Object>, Integer> colonneJoursRetard;

    @FXML
    private BarChart<String, Number> graphiqueEmprunts;

    private StatistiquesDAO statistiquesDAO;
    private ObservableList<Map<String, Object>> listeLivresEmpruntes;
    private ObservableList<Map<String, Object>> listeUtilisateursActifs;
    private ObservableList<Map<String, Object>> listeEmpruntsRetard;

    @FXML
    public void initialize() {
        statistiquesDAO = new StatistiquesDAO();
        
        listeLivresEmpruntes = FXCollections.observableArrayList();
        listeUtilisateursActifs = FXCollections.observableArrayList();
        listeEmpruntsRetard = FXCollections.observableArrayList();

        configurerTableaux();
        actualiserStatistiques();
    }

    private void configurerTableaux() {

        colonneTitreLivre.setCellValueFactory(cellData -> {
            Map<String, Object> livre = cellData.getValue();
            return new javafx.beans.property.SimpleStringProperty((String) livre.get("titre"));
        });
        colonneAuteurLivre.setCellValueFactory(cellData -> {
            Map<String, Object> livre = cellData.getValue();
            return new javafx.beans.property.SimpleStringProperty((String) livre.get("auteur"));
        });
        colonneNbEmprunts.setCellValueFactory(cellData -> {
            Map<String, Object> livre = cellData.getValue();
            return new javafx.beans.property.SimpleIntegerProperty((Integer) livre.get("nombreEmprunts")).asObject();
        });
        tableauLivresPlusEmpruntes.setItems(listeLivresEmpruntes);


        colonneNomUtilisateur.setCellValueFactory(cellData -> {
            Map<String, Object> user = cellData.getValue();
            return new javafx.beans.property.SimpleStringProperty(
                user.get("prenom") + " " + user.get("nom")
            );
        });
        colonneMatriculeUtilisateur.setCellValueFactory(cellData -> {
            Map<String, Object> user = cellData.getValue();
            return new javafx.beans.property.SimpleStringProperty((String) user.get("matricule"));
        });
        colonneTypeUtilisateur.setCellValueFactory(cellData -> {
            Map<String, Object> user = cellData.getValue();
            return new javafx.beans.property.SimpleStringProperty((String) user.get("typeUtilisateur"));
        });
        colonneNbEmpruntsUtilisateur.setCellValueFactory(cellData -> {
            Map<String, Object> user = cellData.getValue();
            return new javafx.beans.property.SimpleIntegerProperty((Integer) user.get("nombreEmprunts")).asObject();
        });
        tableauUtilisateursActifs.setItems(listeUtilisateursActifs);


        colonneNomRetard.setCellValueFactory(cellData -> {
            Map<String, Object> emp = cellData.getValue();
            return new javafx.beans.property.SimpleStringProperty(
                emp.get("prenom") + " " + emp.get("nom") + " (" + emp.get("matricule") + ")"
            );
        });
        colonneTitreRetard.setCellValueFactory(cellData -> {
            Map<String, Object> emp = cellData.getValue();
            return new javafx.beans.property.SimpleStringProperty((String) emp.get("titre"));
        });
        colonneDateRetourPrevueRetard.setCellValueFactory(cellData -> {
            Map<String, Object> emp = cellData.getValue();
            java.sql.Date date = (java.sql.Date) emp.get("dateRetourPrevue");
            String dateStr = date != null ? date.toLocalDate().format(DateTimeFormatter.ofPattern("dd/MM/yyyy")) : "";
            return new javafx.beans.property.SimpleStringProperty(dateStr);
        });
        colonneJoursRetard.setCellValueFactory(cellData -> {
            Map<String, Object> emp = cellData.getValue();
            return new javafx.beans.property.SimpleIntegerProperty((Integer) emp.get("joursRetard")).asObject();
        });
        tableauEmpruntsRetard.setItems(listeEmpruntsRetard);
    }

    @FXML
    private void actualiserStatistiques() {
        try {

            Map<String, Integer> stats = statistiquesDAO.obtenirStatistiquesGlobales();
            labelTotalLivres.setText(String.valueOf(stats.getOrDefault("totalLivres", 0)));
            labelTotalUtilisateurs.setText(String.valueOf(stats.getOrDefault("totalUtilisateurs", 0)));
            labelTotalEmprunts.setText(String.valueOf(stats.getOrDefault("totalEmprunts", 0)));
            labelEmpruntsActifs.setText(String.valueOf(stats.getOrDefault("empruntsActifs", 0)));
            labelEmpruntsRetard.setText(String.valueOf(stats.getOrDefault("empruntsRetard", 0)));
            labelLivresDisponibles.setText(String.valueOf(stats.getOrDefault("livresDisponibles", 0)));


            List<Map<String, Object>> livres = statistiquesDAO.obtenirLivresPlusEmpruntes(10);
            listeLivresEmpruntes.setAll(livres);


            List<Map<String, Object>> utilisateurs = statistiquesDAO.obtenirUtilisateursPlusActifs(10);
            listeUtilisateursActifs.setAll(utilisateurs);


            List<Map<String, Object>> retards = statistiquesDAO.obtenirEmpruntsEnRetard();
            listeEmpruntsRetard.setAll(retards);


            mettreAJourGraphique();

        } catch (SQLException e) {
            afficherErreur("Erreur lors du chargement des statistiques : " + e.getMessage());
        }
    }

    private void mettreAJourGraphique() {
        graphiqueEmprunts.getData().clear();
        
        XYChart.Series<String, Number> series = new XYChart.Series<>();
        series.setName("Nombre d'emprunts");
        
        try {
            List<Map<String, Object>> livres = statistiquesDAO.obtenirLivresPlusEmpruntes(5);
            for (Map<String, Object> livre : livres) {
                String titre = (String) livre.get("titre");

                if (titre.length() > 20) {
                    titre = titre.substring(0, 17) + "...";
                }
                Integer nbEmprunts = (Integer) livre.get("nombreEmprunts");
                series.getData().add(new XYChart.Data<>(titre, nbEmprunts));
            }
        } catch (SQLException e) {
            e.printStackTrace();
        }
        
        graphiqueEmprunts.getData().add(series);
    }

    @FXML
    private void exporterCSV() {
        FileChooser fileChooser = new FileChooser();
        fileChooser.setTitle("Exporter les statistiques en CSV");
        fileChooser.getExtensionFilters().add(
            new FileChooser.ExtensionFilter("Fichiers CSV", "*.csv")
        );
        fileChooser.setInitialFileName("statistiques_bibliotheque.csv");
        
        File file = fileChooser.showSaveDialog(null);
        if (file != null) {
            try (FileWriter writer = new FileWriter(file)) {

                writer.write("=== STATISTIQUES GLOBALES ===\n");
                writer.write("Total Livres," + labelTotalLivres.getText() + "\n");
                writer.write("Total Utilisateurs," + labelTotalUtilisateurs.getText() + "\n");
                writer.write("Total Emprunts," + labelTotalEmprunts.getText() + "\n");
                writer.write("Emprunts Actifs," + labelEmpruntsActifs.getText() + "\n");
                writer.write("Emprunts en Retard," + labelEmpruntsRetard.getText() + "\n");
                writer.write("Livres Disponibles," + labelLivresDisponibles.getText() + "\n\n");


                writer.write("=== LIVRES LES PLUS EMPRUNTÉS ===\n");
                writer.write("Titre,Auteur,Nombre d'emprunts\n");
                for (Map<String, Object> livre : listeLivresEmpruntes) {
                    writer.write(livre.get("titre") + ",");
                    writer.write(livre.get("auteur") + ",");
                    writer.write(livre.get("nombreEmprunts") + "\n");
                }
                writer.write("\n");


                writer.write("=== UTILISATEURS LES PLUS ACTIFS ===\n");
                writer.write("Nom,Prénom,Matricule,Type,Nombre d'emprunts\n");
                for (Map<String, Object> user : listeUtilisateursActifs) {
                    writer.write(user.get("nom") + ",");
                    writer.write(user.get("prenom") + ",");
                    writer.write(user.get("matricule") + ",");
                    writer.write(user.get("typeUtilisateur") + ",");
                    writer.write(user.get("nombreEmprunts") + "\n");
                }
                writer.write("\n");


                writer.write("=== EMPRUNTS EN RETARD ===\n");
                writer.write("Utilisateur,Matricule,Livre,Date retour prévue,Jours de retard\n");
                for (Map<String, Object> emp : listeEmpruntsRetard) {
                    writer.write(emp.get("prenom") + " " + emp.get("nom") + ",");
                    writer.write(emp.get("matricule") + ",");
                    writer.write(emp.get("titre") + ",");
                    java.sql.Date date = (java.sql.Date) emp.get("dateRetourPrevue");
                    String dateStr = date != null ? date.toLocalDate().format(DateTimeFormatter.ofPattern("dd/MM/yyyy")) : "";
                    writer.write(dateStr + ",");
                    writer.write(emp.get("joursRetard") + "\n");
                }

                afficherSucces("Export CSV réussi : " + file.getAbsolutePath());
            } catch (IOException e) {
                afficherErreur("Erreur lors de l'export : " + e.getMessage());
            }
        }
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

