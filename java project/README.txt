SYSTÈME DE GESTION DE BIBLIOTHÈQUE UNIVERSITAIRE


DESCRIPTION: application JavaFX pour la gestion d'une bibliothèque universitaire permettant
la gestion des utilisateurs (étudiants et enseignants), des livres et des emprunts.


TECHNOLOGIES UTILISÉES :
- Java 11
- JavaFX 17.0.2
- MySQL 8.0
- JDBC (MySQL Connector)
- Maven (gestion des dépendances)

$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$

STRUCTURE DU PROJET

src/main/java/com/bibliotheque/
    ├── Main.java                           (Point d'entrée de l'application)
    ├── model/                              (Classes modèles)
    │   ├── Utilisateur.java
    │   ├── Livre.java
    │   ├── Emprunt.java
    │   └── Reservation.java
    ├── dao/                                (objets d'accès aux données)
    │   ├── UtilisateurDAO.java
    │   ├── LivreDAO.java
    │   ├── EmpruntDAO.java
    │   ├── ReservationDAO.java
    │   └── StatistiquesDAO.java
    ├── database/                           (Gestion de la base de données)
    │   └── DatabaseManager.java
    └── controller/                         (Contrôleurs JavaFX)
        ├── AuthentificationController.java
        ├── MainController.java
        ├── GestionUtilisateursController.java
        ├── GestionLivresController.java
        ├── GestionEmpruntsController.java
        ├── GestionReservationsController.java
        └── StatistiquesController.java

src/main/resources/com/bibliotheque/view/
    ├── AuthentificationView.fxml          (Vue de connexion)
    ├── MainView.fxml                       (Vue principale)
    ├── GestionUtilisateursView.fxml
    ├── GestionLivresView.fxml
    ├── GestionEmpruntsView.fxml
    ├── GestionReservationsView.fxml       (Gestion des réservations)
    └── StatistiquesView.fxml              (Statistiques et rapports)

sql/
    ├── create_database.sql                 (Script de création des tables principales)
    ├── insert_sample_data.sql              (Script d'insertion de données d'exemple)
    └── authenfication_reservation.sql      (Script pour : authentification et réservations)

$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$


INSTALLATION ET CONFIGURATION

   Configuration de la base de données:
   - Créer la base de données MySQL en exécutant le script: sql/create_database.sql
   - Nous avons inséré des données d'exemple : sql/insert_sample_data.sql

   Configuration de la connexion:
   - Ouvrir le fichier: src/main/java/com/bibliotheque/database/DatabaseManager.java
   - Définir USER et PASSWORD selon la configuration MySQL

   Compilation et exécution avec Maven:
   - Compiler le projet: mvn clean compile
   - Exécuter l'application: mvn javafx:run

   Exécution avec IntelliJ IDEA:
   - Importer le projet comme projet Maven
   - Configurer le SDK Java (JDK 11+)
   - Exécuter la classe Main.java

$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$

1. GESTION DES UTILISATEURS
   - Ajouter un utilisateur (étudiant ou enseignant)
   - Modifier les informations d'un utilisateur
   - Supprimer un utilisateur (si aucun emprunt actif)
   - Rechercher un utilisateur par nom, prénom ou matricule
   - Afficher la liste de tous les utilisateurs

2. GESTION DES LIVRES
   - Ajouter un livre (titre, auteur, ISBN, quantité)
   - Modifier les informations d'un livre
   - Supprimer un livre
   - Rechercher un livre par titre, auteur ou ISBN
   - Consulter la disponibilité d'un livre
   - Afficher la liste de tous les livres

3. GESTION DES EMPRUNTS
   - Enregistrer un nouvel emprunt
     $ Vérification de la disponibilité du livre
     $ Respect des limites d'emprunts (3 pour étudiants, 5 pour enseignants)
     $ Durée d'emprunt: 14 jours
   - Enregistrer le retour d'un livre
     $ Calcul automatique des pénalités en cas de retard
     $ Pénalité: 1 unité par jour de retard
   - Afficher les emprunts actifs
   - Afficher l'historique des emprunts
   - Mise à jour automatique du statut retardé
   - Notifications automatiques pour les emprunts en retard

4. AUTHENTIFICATION
   - Système de connexion administrateur
   - Compte par défaut: admin / admin123

5. STATISTIQUES ET RAPPORTS
   - Statistiques globales (nombre de livres, utilisateurs, emprunts)
   - Livres les plus empruntés
   - Utilisateurs les plus actifs
   - Liste des emprunts en retard
   - Export des statistiques en CSV
   - Graphiques de visualisation des données

6. GESTION DES RÉSERVATIONS
   - Réserver un livre non disponible
   - Liste des réservations actives
   - Confirmation automatique quand un livre devient disponible
   - Annulation de réservation

$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$

RÈGLES MÉTIER

- Étudiant: maximum 3 emprunts simultanés
- Enseignant: maximum 5 emprunts simultanés
- Durée d'emprunt: 14 jours
- Pénalité: 1 unité par jour de retard
- Un livre ne peut pas être emprunté s'il n'est pas disponible
- Le matricule et l'ISBN doivent être uniques

$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$

Le lien de la vidéo :
https://drive.google.com/file/d/1Y5EhaMm4WILuKGQYWebrY29pWduRQCp1/view?usp=drive_link
 

$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
lien de la vidéo:
https://drive.google.com/file/d/1Y5EhaMm4WILuKGQYWebrY29pWduRQCp1/view?usp=drive_link
