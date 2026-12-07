package com.bibliotheque;

import javafx.application.Application;
import javafx.application.Platform;
import javafx.fxml.FXMLLoader;
import javafx.scene.Parent;
import javafx.scene.Scene;
import javafx.scene.control.Alert;
import javafx.stage.Stage;
import com.bibliotheque.database.DatabaseManager;

import java.sql.SQLException;

public class Main extends Application {

    @Override
    public void start(Stage primaryStage) throws Exception {
        try {

            DatabaseManager.getInstance().connect();
        } catch (SQLException e) {
            Alert alert = new Alert(Alert.AlertType.ERROR);
            alert.setTitle("Erreur de Connexion à la Base de Données");
            alert.setHeaderText("Impossible de se connecter à MySQL");
            alert.setContentText(
                "Erreur: " + e.getMessage() + "\n\n" +
                "VÉRIFIEZ:\n" +
                "1. MySQL est démarré (sudo systemctl start mysql)\n" +
                "2. La base de données 'bibliotheque_universitaire' existe\n" +
                "3. Les identifiants dans DatabaseManager.java sont corrects\n" +
                "4. L'utilisateur MySQL a les droits d'accès\n\n" +
                "Pour créer la base de données, exécutez:\n" +
                "mysql -u root -p < sql/create_database.sql"
            );
            alert.showAndWait();
            Platform.exit();
            return;
        }


        Parent root = FXMLLoader.load(getClass().getResource("/com/bibliotheque/view/AuthentificationView.fxml"));
        primaryStage.setTitle("Connexion - Bibliothèque Universitaire");
        primaryStage.setScene(new Scene(root, 500, 400));
        primaryStage.setResizable(false);
        primaryStage.show();
    }

    @Override
    public void stop() throws Exception {
        try {
            DatabaseManager.getInstance().disconnect();
        } catch (SQLException e) {
            System.err.println("Erreur lors de la fermeture de la connexion: " + e.getMessage());
        }
        super.stop();
    }

    public static void main(String[] args) {
        launch(args);
    }
}
