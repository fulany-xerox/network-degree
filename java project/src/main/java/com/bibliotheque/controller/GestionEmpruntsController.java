package com.bibliotheque.controller;

import com.bibliotheque.dao.EmpruntDAO;
import com.bibliotheque.dao.LivreDAO;
import com.bibliotheque.dao.UtilisateurDAO;
import com.bibliotheque.model.Emprunt;
import com.bibliotheque.model.Livre;
import com.bibliotheque.model.Utilisateur;
import javafx.collections.FXCollections;
import javafx.collections.ObservableList;
import javafx.fxml.FXML;
import javafx.scene.control.*;
import javafx.scene.control.cell.PropertyValueFactory;

import java.sql.SQLException;
import java.time.LocalDate;
import java.time.format.DateTimeFormatter;
import java.util.List;

public class GestionEmpruntsController {

    @FXML
    private ComboBox<Utilisateur> champUtilisateur;
    @FXML
    private ComboBox<Livre> champLivre;
    @FXML
    private TableView<Emprunt> tableauEmpruntsActifs;
    @FXML
    private TableColumn<Emprunt, Integer> colonneIdActif;
    @FXML
    private TableColumn<Emprunt, String> colonneUtilisateurActif;
    @FXML
    private TableColumn<Emprunt, String> colonneLivreActif;
    @FXML
    private TableColumn<Emprunt, String> colonneDateEmprunt;
    @FXML
    private TableColumn<Emprunt, String> colonneDateRetourPrevue;
    @FXML
    private TableColumn<Emprunt, String> colonneStatut;
    @FXML
    private TableView<Emprunt> tableauHistorique;
    @FXML
    private TableColumn<Emprunt, Integer> colonneIdHist;
    @FXML
    private TableColumn<Emprunt, String> colonneUtilisateurHist;
    @FXML
    private TableColumn<Emprunt, String> colonneLivreHist;
    @FXML
    private TableColumn<Emprunt, String> colonneDateEmpruntHist;
    @FXML
    private TableColumn<Emprunt, String> colonneDateRetourPrevueHist;
    @FXML
    private TableColumn<Emprunt, String> colonneDateRetourEffective;
    @FXML
    private TableColumn<Emprunt, Double> colonnePenalite;
    @FXML
    private Tab tabEmpruntsActifs;
    @FXML
    private Tab tabHistorique;
    @FXML
    private Label labelInfoUtilisateur;

    private EmpruntDAO empruntDAO;
    private UtilisateurDAO utilisateurDAO;
    private LivreDAO livreDAO;
    private ObservableList<Emprunt> listeEmpruntsActifs;
    private ObservableList<Emprunt> listeHistorique;
    private ObservableList<Utilisateur> listeUtilisateurs;
    private ObservableList<Livre> listeLivres;

    private static final int DUREE_EMPRUNT_JOURS = 14;
    private static final double PENALITE_PAR_JOUR = 1.0;

    @FXML
    public void initialize() {
        empruntDAO = new EmpruntDAO();
        utilisateurDAO = new UtilisateurDAO();
        livreDAO = new LivreDAO();

        listeEmpruntsActifs = FXCollections.observableArrayList();
        listeHistorique = FXCollections.observableArrayList();
        listeUtilisateurs = FXCollections.observableArrayList();
        listeLivres = FXCollections.observableArrayList();

        configurerTableaux();
        chargerDonnees();
        
        champUtilisateur.setOnAction(e -> afficherInfoUtilisateur());
        champLivre.setOnAction(e -> verifierDisponibilite());
    }

    private void configurerTableaux() {
        DateTimeFormatter formatter = DateTimeFormatter.ofPattern("dd/MM/yyyy");

        colonneIdActif.setCellValueFactory(new PropertyValueFactory<>("idEmprunt"));
        colonneUtilisateurActif.setCellValueFactory(cellData -> {
            try {
                Utilisateur u = utilisateurDAO.trouverParId(cellData.getValue().getIdUtilisateur());
                return new javafx.beans.property.SimpleStringProperty(u != null ? u.getNomComplet() : "");
            } catch (SQLException e) {
                return new javafx.beans.property.SimpleStringProperty("");
            }
        });
        colonneLivreActif.setCellValueFactory(cellData -> {
            try {
                Livre l = livreDAO.trouverParId(cellData.getValue().getIdLivre());
                return new javafx.beans.property.SimpleStringProperty(l != null ? l.getTitre() : "");
            } catch (SQLException e) {
                return new javafx.beans.property.SimpleStringProperty("");
            }
        });
        colonneDateEmprunt.setCellValueFactory(cellData -> {
            LocalDate date = cellData.getValue().getDateEmprunt();
            return new javafx.beans.property.SimpleStringProperty(date != null ? date.format(formatter) : "");
        });
        colonneDateRetourPrevue.setCellValueFactory(cellData -> {
            LocalDate date = cellData.getValue().getDateRetourPrevue();
            return new javafx.beans.property.SimpleStringProperty(date != null ? date.format(formatter) : "");
        });
        colonneStatut.setCellValueFactory(cellData -> {
            Emprunt.StatutEmprunt statut = cellData.getValue().getStatut();
            return new javafx.beans.property.SimpleStringProperty(statut != null ? statut.getValeur() : "");
        });

        tableauEmpruntsActifs.setItems(listeEmpruntsActifs);

        colonneIdHist.setCellValueFactory(new PropertyValueFactory<>("idEmprunt"));
        colonneUtilisateurHist.setCellValueFactory(cellData -> {
            try {
                Utilisateur u = utilisateurDAO.trouverParId(cellData.getValue().getIdUtilisateur());
                return new javafx.beans.property.SimpleStringProperty(u != null ? u.getNomComplet() : "");
            } catch (SQLException e) {
                return new javafx.beans.property.SimpleStringProperty("");
            }
        });
        colonneLivreHist.setCellValueFactory(cellData -> {
            try {
                Livre l = livreDAO.trouverParId(cellData.getValue().getIdLivre());
                return new javafx.beans.property.SimpleStringProperty(l != null ? l.getTitre() : "");
            } catch (SQLException e) {
                return new javafx.beans.property.SimpleStringProperty("");
            }
        });
        colonneDateEmpruntHist.setCellValueFactory(cellData -> {
            LocalDate date = cellData.getValue().getDateEmprunt();
            return new javafx.beans.property.SimpleStringProperty(date != null ? date.format(formatter) : "");
        });
        colonneDateRetourPrevueHist.setCellValueFactory(cellData -> {
            LocalDate date = cellData.getValue().getDateRetourPrevue();
            return new javafx.beans.property.SimpleStringProperty(date != null ? date.format(formatter) : "");
        });
        colonneDateRetourEffective.setCellValueFactory(cellData -> {
            LocalDate date = cellData.getValue().getDateRetourEffective();
            return new javafx.beans.property.SimpleStringProperty(date != null ? date.format(formatter) : "");
        });
        colonnePenalite.setCellValueFactory(new PropertyValueFactory<>("penalite"));

        tableauHistorique.setItems(listeHistorique);
    }

    private void chargerDonnees() {
        try {
            listeUtilisateurs.setAll(utilisateurDAO.lister());
            listeLivres.setAll(livreDAO.lister());
            champUtilisateur.setItems(listeUtilisateurs);
            champLivre.setItems(listeLivres);
            
            actualiserEmpruntsActifs();
            actualiserHistorique();

            verifierEtNotifierRetards();
        } catch (SQLException e) {
            afficherErreur("Erreur lors du chargement : " + e.getMessage());
        }
    }
    
    private void verifierEtNotifierRetards() {
        try {
            List<Emprunt> empruntsRetard = empruntDAO.listerEmpruntsActifs().stream()
                .filter(e -> e.getStatut() == Emprunt.StatutEmprunt.RETARDE)
                .collect(java.util.stream.Collectors.toList());
            
            if (!empruntsRetard.isEmpty()) {
                StringBuilder message = new StringBuilder("⚠️ NOTIFICATION DE RETARD\n\n");
                message.append("Il y a ").append(empruntsRetard.size()).append(" emprunt(s) en retard:\n\n");
                
                for (Emprunt emp : empruntsRetard.subList(0, Math.min(5, empruntsRetard.size()))) {
                    try {
                        Utilisateur u = utilisateurDAO.trouverParId(emp.getIdUtilisateur());
                        Livre l = livreDAO.trouverParId(emp.getIdLivre());
                        long joursRetard = emp.calculerJoursRetard();
                        message.append("• ").append(u != null ? u.getNomComplet() : "Utilisateur").append(" - ");
                        message.append(l != null ? l.getTitre() : "Livre").append(" (");
                        message.append(joursRetard).append(" jour(s) de retard)\n");
                    } catch (SQLException e) {

                    }
                }
                
                if (empruntsRetard.size() > 5) {
                    message.append("\n... et ").append(empruntsRetard.size() - 5).append(" autre(s)");
                }
                
                Alert alert = new Alert(Alert.AlertType.WARNING);
                alert.setTitle("Emprunts en Retard");
                alert.setHeaderText("Notification de Retard");
                alert.setContentText(message.toString());
                alert.showAndWait();
            }
        } catch (SQLException e) {
        }
    }

    @FXML
    private void enregistrerEmprunt() {
        try {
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

            if (!livre.estDisponible()) {
                afficherErreur("Ce livre n'est pas disponible.");
                return;
            }
            
            int nbEmpruntsActifs = utilisateurDAO.compterEmpruntsActifs(utilisateur.getIdUtilisateur());
            int maxEmprunts = utilisateur.getTypeUtilisateur().getMaxEmprunts();
            
            if (nbEmpruntsActifs >= maxEmprunts) {
                afficherErreur("Limite d'emprunts atteinte (" + maxEmprunts + ").");
                return;
            }


            Emprunt emprunt = new Emprunt();
            emprunt.setIdUtilisateur(utilisateur.getIdUtilisateur());
            emprunt.setIdLivre(livre.getIdLivre());
            emprunt.setDateEmprunt(LocalDate.now());
            emprunt.setDateRetourPrevue(LocalDate.now().plusDays(DUREE_EMPRUNT_JOURS));
            emprunt.setStatut(Emprunt.StatutEmprunt.EN_COURS);

            empruntDAO.ajouter(emprunt);
            livreDAO.decrementerQuantite(livre.getIdLivre());
            
            afficherSucces("Emprunt enregistré avec succès !");
            reinitialiserFormulaire();
            actualiserEmpruntsActifs();
            chargerDonnees();
        } catch (SQLException e) {
            afficherErreur("Erreur lors de l'enregistrement : " + e.getMessage());
        }
    }

    @FXML
    private void enregistrerRetour() {
        Emprunt empruntSelectionne = tableauEmpruntsActifs.getSelectionModel().getSelectedItem();
        if (empruntSelectionne == null) {
            afficherErreur("Veuillez sélectionner un emprunt à retourner.");
            return;
        }

        try {
            LocalDate dateRetour = LocalDate.now();
            long joursRetard = empruntSelectionne.calculerJoursRetard();
            double penalite = joursRetard > 0 ? joursRetard * PENALITE_PAR_JOUR : 0.0;

            empruntDAO.retourner(empruntSelectionne.getIdEmprunt(), dateRetour, penalite);
            livreDAO.incrementerQuantite(empruntSelectionne.getIdLivre());

            afficherSucces("Retour enregistré avec succès !" + 
                          (penalite > 0 ? "\nPénalité calculée: " + penalite + " unités" : ""));
            actualiserEmpruntsActifs();
            actualiserHistorique();
            chargerDonnees();
        } catch (SQLException e) {
            afficherErreur("Erreur lors du retour : " + e.getMessage());
        }
    }

    @FXML
    private void actualiserEmpruntsActifs() {
        try {
            empruntDAO.mettreAJourStatutRetard();
            listeEmpruntsActifs.setAll(empruntDAO.listerEmpruntsActifs());

            int nbRetards = (int) listeEmpruntsActifs.stream()
                .filter(e -> e.getStatut() == Emprunt.StatutEmprunt.RETARDE)
                .count();
            
            if (nbRetards > 0) {
                afficherNotificationRetard(nbRetards);
            }
        } catch (SQLException e) {
            afficherErreur("Erreur lors du chargement : " + e.getMessage());
        }
    }
    
    private void afficherNotificationRetard(int nbRetards) {
        Alert alert = new Alert(Alert.AlertType.WARNING);
        alert.setTitle("Notification de Retard");
        alert.setHeaderText("Emprunts en retard détectés");
        alert.setContentText("Il y a " + nbRetards + " emprunt(s) en retard.\n" +
                           "Veuillez consulter la liste des emprunts actifs.");
        alert.showAndWait();
    }

    @FXML
    private void actualiserHistorique() {
        try {
            listeHistorique.setAll(empruntDAO.listerHistorique());
        } catch (SQLException e) {
            afficherErreur("Erreur lors du chargement : " + e.getMessage());
        }
    }

    private void afficherInfoUtilisateur() {
        Utilisateur utilisateur = champUtilisateur.getValue();
        if (utilisateur != null) {
            try {
                int nbEmprunts = utilisateurDAO.compterEmpruntsActifs(utilisateur.getIdUtilisateur());
                int maxEmprunts = utilisateur.getTypeUtilisateur().getMaxEmprunts();
                labelInfoUtilisateur.setText("Emprunts actuels: " + nbEmprunts + "/" + maxEmprunts);
            } catch (SQLException e) {
                labelInfoUtilisateur.setText("");
            }
        } else {
            labelInfoUtilisateur.setText("");
        }
    }

    private void verifierDisponibilite() {
        Livre livre = champLivre.getValue();
        if (livre != null && !livre.estDisponible()) {
            afficherAvertissement("Ce livre n'est pas disponible (" + livre.getQuantiteDisponible() + " disponible(s)).");
        }
    }

    private void reinitialiserFormulaire() {
        champUtilisateur.setValue(null);
        champLivre.setValue(null);
        labelInfoUtilisateur.setText("");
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

    private void afficherAvertissement(String message) {
        Alert alert = new Alert(Alert.AlertType.WARNING);
        alert.setTitle("Avertissement");
        alert.setHeaderText(null);
        alert.setContentText(message);
        alert.showAndWait();
    }
}

