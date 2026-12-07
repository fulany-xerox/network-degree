
-- Suppression des tables si elles existent (pour les tests)
DROP TABLE IF EXISTS intervention CASCADE;
DROP TABLE IF EXISTS panne CASCADE;
DROP TABLE IF EXISTS emprunt CASCADE;
DROP TABLE IF EXISTS ordinateur CASCADE;
DROP TABLE IF EXISTS ecran CASCADE;
DROP TABLE IF EXISTS imprimante CASCADE;
DROP TABLE IF EXISTS materiel CASCADE;
DROP TABLE IF EXISTS personne CASCADE;

-- Table PERSONNE
CREATE TABLE personne (
    id_personne SERIAL PRIMARY KEY,
    nom VARCHAR(50) NOT NULL,
    prenom VARCHAR(50) NOT NULL,
    fonction VARCHAR(100),
    type_personne VARCHAR(10) CHECK (type_personne IN ('PER', 'PATS', 'AUTRE')) NOT NULL
);

-- Table MATERIEL (table mère)
CREATE TABLE materiel (
    numero_serie VARCHAR(20) PRIMARY KEY,
    type_materiel VARCHAR(20) CHECK (type_materiel IN ('ORDINATEUR', 'ECRAN', 'IMPRIMANTE')) NOT NULL,
    date_achat DATE NOT NULL,
    fournisseur VARCHAR(100) NOT NULL,
    prix_achat DECIMAL(10,2) NOT NULL,
    marque VARCHAR(50) NOT NULL,
    lieu_affectation VARCHAR(10) NOT NULL,
    contrat_maintenance BOOLEAN DEFAULT FALSE,
    duree_maintenance INTEGER,
    etat VARCHAR(20) DEFAULT 'DISPONIBLE' CHECK (etat IN ('DISPONIBLE', 'EMPRUNTE', 'EN_PANNE', 'EN_REPARATION'))
);

-- Table ORDINATEUR
CREATE TABLE ordinateur (
    numero_serie VARCHAR(20) PRIMARY KEY REFERENCES materiel(numero_serie) ON DELETE CASCADE,
    ram_mo INTEGER NOT NULL,
    processeur VARCHAR(50) NOT NULL,
    cadence_ghz DECIMAL(3,1) NOT NULL,
    taille_disque_go INTEGER NOT NULL,
    nb_ports_com INTEGER DEFAULT 0
);

-- Table ECRAN
CREATE TABLE ecran (
    numero_serie VARCHAR(20) PRIMARY KEY REFERENCES materiel(numero_serie) ON DELETE CASCADE,
    taille_pouces DECIMAL(4,1) NOT NULL,
    type_ecran VARCHAR(20) NOT NULL,
    designation VARCHAR(100),
    ref_magasin VARCHAR(50),
    numero_magasin INTEGER
);

-- Table IMPRIMANTE
CREATE TABLE imprimante (
    numero_serie VARCHAR(20) PRIMARY KEY REFERENCES materiel(numero_serie) ON DELETE CASCADE,
    couleur VARCHAR(10) CHECK (couleur IN ('OUI', 'NON')),
    type_impression VARCHAR(20) NOT NULL,
    nb_pages_min INTEGER NOT NULL
);

-- Table PANNE
CREATE TABLE panne (
    id_panne SERIAL PRIMARY KEY,
    numero_serie_materiel VARCHAR(20) NOT NULL REFERENCES materiel(numero_serie),
    date_panne DATE NOT NULL,
    descriptif_panne TEXT NOT NULL
);

-- Table INTERVENTION
CREATE TABLE intervention (
    id_intervention SERIAL PRIMARY KEY,
    id_panne INTEGER NOT NULL REFERENCES panne(id_panne),
    date_envoi DATE NOT NULL,
    reparee_par VARCHAR(100) NOT NULL,
    date_retour DATE,
    frais_reparation DECIMAL(10,2),
    pieces_changees TEXT
);

-- Table EMPRUNT
CREATE TABLE emprunt (
    id_emprunt SERIAL PRIMARY KEY,
    numero_serie_materiel VARCHAR(20) NOT NULL REFERENCES materiel(numero_serie),
    id_personne INTEGER NOT NULL REFERENCES personne(id_personne),
    date_emprunt DATE NOT NULL,
    date_retour_prevue DATE NOT NULL,
    date_retour_effective DATE,
    motif TEXT,
    CONSTRAINT check_dates CHECK (date_retour_prevue >= date_emprunt)
);

-- Insertion de quelques données 

-- Personnes
INSERT INTO personne (nom, prenom, fonction, type_personne) VALUES
('DIALLO', 'Amadou', 'Directeur adjoint', 'PER'),
('FALL', 'Fatou', 'Chef de département', 'PER'),
('SARR', 'Omar', 'Chef service pédagogique', 'PATS'),
('BA', 'Aïssatou', 'Secrétaire', 'PATS'),
('NDIAYE', 'Moussa', 'Étudiant', 'AUTRE');

-- Matériel - Ordinateur
INSERT INTO materiel VALUES ('159864A', 'ORDINATEUR', '2025-05-06', 'Global Solutions Technologies', 600000.00, 'IBM', 'FS11 A', TRUE, 12, 'DISPONIBLE');
INSERT INTO ordinateur VALUES ('159864A', 128, 'Pentium', 1.5, 20, 3);

INSERT INTO materiel VALUES ('6566676E', 'ORDINATEUR', '2025-03-15', 'Global Solutions Technologies', 500000.00, 'DELL', 'BIB01', TRUE, 12, 'EN_PANNE' );
INSERT INTO ordinateur VALUES ('6566676E', 256, 'Core i5', 2.3, 500, 2);




-- Matériel - Écran
INSERT INTO materiel VALUES ('258989463', 'ECRAN', '2023-01-10', 'Coumba Informatique', 125000.00, 'Samsung', 'STOCK', FALSE, NULL, 'DISPONIBLE');
INSERT INTO ecran VALUES ('258989463', 17.0, 'TFT', 'Écran Samsung 17 pouces', 'REF-SAMSUNG-17', 1001);

-- Matériel - Imprimante
INSERT INTO materiel VALUES ('8965789D', 'IMPRIMANTE', '2025-04-20', 'Global Solutions Technologies', 750000.00, 'HP', 'FB01', TRUE, 24, 'DISPONIBLE');
INSERT INTO imprimante VALUES ('8965789D', 'NON', 'Laser Jet 5', 12);

-- Panne et Intervention (basées sur le document)
INSERT INTO panne (numero_serie_materiel, date_panne, descriptif_panne) VALUES
('6566676E', '2025-04-06', 'alimentation H.S. et le disque dur semble avoir quelques problèmes');

INSERT INTO intervention (id_panne, date_envoi, reparee_par, date_retour, frais_reparation, pieces_changees) VALUES
(1, '2025-04-07', 'Global Solutions Technologies', '2025-04-15', 27500.00, 'Alimentation + réinstallation système');

-- Index pour améliorer les performances
CREATE INDEX idx_materiel_type ON materiel(type_materiel);
CREATE INDEX idx_materiel_lieu ON materiel(lieu_affectation);
CREATE INDEX idx_panne_materiel ON panne(numero_serie_materiel);
CREATE INDEX idx_emprunt_materiel ON emprunt(numero_serie_materiel);
CREATE INDEX idx_emprunt_personne ON emprunt(id_personne);

CREATE VIEW vue_materiel_complet AS
SELECT 
    m.numero_serie,
    m.type_materiel,
    m.marque,
    m.date_achat,
    m.prix_achat,
    m.lieu_affectation,
    m.etat,
    CASE 
        WHEN m.type_materiel = 'ORDINATEUR' THEN CONCAT(o.processeur, ' ', o.cadence_ghz, 'GHz, RAM: ', o.ram_mo, 'Mo')
        WHEN m.type_materiel = 'ECRAN' THEN CONCAT(e.taille_pouces, ' pouces ', e.type_ecran)
        WHEN m.type_materiel = 'IMPRIMANTE' THEN CONCAT(i.type_impression, ' - ', i.nb_pages_min, ' pages/min')
    END as caracteristiques
FROM materiel m
LEFT JOIN ordinateur o ON m.numero_serie = o.numero_serie
LEFT JOIN ecran e ON m.numero_serie = e.numero_serie  
LEFT JOIN imprimante i ON m.numero_serie = i.numero_serie;

CREATE VIEW vue_emprunts_actifs AS
SELECT 
    e.id_emprunt,
    m.numero_serie,
    m.type_materiel,
    m.marque,
    p.nom,
    p.prenom,
    p.type_personne,
    e.date_emprunt,
    e.date_retour_prevue,
    CASE 
        WHEN e.date_retour_prevue < CURRENT_DATE THEN 'RETARD'
        ELSE 'EN_COURS'
    END as statut
FROM emprunt e
JOIN materiel m ON e.numero_serie_materiel = m.numero_serie
JOIN personne p ON e.id_personne = p.id_personne
WHERE e.date_retour_effective IS NULL;