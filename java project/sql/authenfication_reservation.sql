-- Script pour ajouter les tables authentification et réservations

USE bibliotheque_universitaire;

-- Table pour l'authentification simple
CREATE TABLE IF NOT EXISTS administrateurs (
    id_admin INT AUTO_INCREMENT PRIMARY KEY,
    nom_utilisateur VARCHAR(50) UNIQUE NOT NULL,
    mot_de_passe VARCHAR(255) NOT NULL,
    date_creation TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

INSERT INTO administrateurs (nom_utilisateur, mot_de_passe) 
VALUES ('admin', 'admin123') 
ON DUPLICATE KEY UPDATE nom_utilisateur=nom_utilisateur;

-- Table pour les réservations
CREATE TABLE IF NOT EXISTS reservations (
    id_reservation INT AUTO_INCREMENT PRIMARY KEY,
    id_utilisateur INT NOT NULL,
    id_livre INT NOT NULL,
    date_reservation DATE NOT NULL,
    date_expiration DATE NULL,
    statut ENUM('en_attente', 'confirmee', 'annulee', 'expiree') DEFAULT 'en_attente',
    FOREIGN KEY (id_utilisateur) REFERENCES utilisateurs(id_utilisateur) ON DELETE CASCADE,
    FOREIGN KEY (id_livre) REFERENCES livres(id_livre) ON DELETE CASCADE,
    INDEX idx_utilisateur_reservation (id_utilisateur),
    INDEX idx_livre_reservation (id_livre),
    INDEX idx_statut_reservation (statut)
);

