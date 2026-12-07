-- Script d'insertion de données d'exemple
-- Utilisez: mysql -u votre_user -p bibliotheque_universitaire < sql/insert_sample_data.sql
-- Ou: sudo mysql bibliotheque_universitaire < sql/insert_sample_data.sql


-- Insertion d'utilisateurs (avec gestion des doublons)
INSERT INTO utilisateurs(nom, prenom, matricule, type_utilisateur) VALUES
('LO', 'Samba', '1001', 'etudiant'),
('DIALLO', 'Moustapha', '1002', 'etudiant'),
('NDIAYE', 'Modou', '103301', 'enseignant'),
('SALL', 'Sophie', '12002', 'enseignant'),
('BA', 'Astou', '98003', 'etudiant'),
('THIAM', 'MASSECK', '98303', 'etudiant');

-- Insertion de livres (avec gestion des doublons)
INSERT INTO livres (titre, auteur, isbn, quantite_totale, quantite_disponible) VALUES
('Introduction à Java', 'John Doe', 'ISBN-001', 5, 5),
('Programmation Orientée Objet', 'Jane Smith', 'ISBN-002', 3, 3),
('Base de données MySQL', 'Bob Wilson', 'ISBN-003', 4, 4),
('JavaFX en action', 'Alice Brown', 'ISBN-004', 2, 2),
('Algorithmes et Structures de données', 'Charlie Davis', 'ISBN-005', 6, 6);