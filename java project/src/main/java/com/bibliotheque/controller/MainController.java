package com.bibliotheque.controller;

import javafx.fxml.FXML;
import javafx.fxml.FXMLLoader;
import javafx.scene.Parent;
import javafx.scene.layout.VBox;
import java.io.IOException;

public class MainController {

    @FXML
    private VBox contentArea;

    @FXML
    private void afficherGestionUtilisateurs() throws IOException {
        chargerVue("/com/bibliotheque/view/GestionUtilisateursView.fxml");
    }

    @FXML
    private void afficherGestionLivres() throws IOException {
        chargerVue("/com/bibliotheque/view/GestionLivresView.fxml");
    }

    @FXML
    private void afficherGestionEmprunts() throws IOException {
        chargerVue("/com/bibliotheque/view/GestionEmpruntsView.fxml");
    }

    @FXML
    private void afficherStatistiques() throws IOException {
        chargerVue("/com/bibliotheque/view/StatistiquesView.fxml");
    }

    @FXML
    private void afficherReservations() throws IOException {
        chargerVue("/com/bibliotheque/view/GestionReservationsView.fxml");
    }

    private void chargerVue(String fxmlPath) throws IOException {
        FXMLLoader loader = new FXMLLoader();
        loader.setLocation(getClass().getResource(fxmlPath));
        Parent root = loader.load();
        contentArea.getChildren().clear();
        contentArea.getChildren().add(root);
    }
}

