package com.bibliotheque.model;

public class Utilisateur {
    private int idUtilisateur;
    private String nom;
    private String prenom;
    private String matricule;
    private TypeUtilisateur typeUtilisateur;

    public enum TypeUtilisateur {
        ETUDIANT("etudiant", 3),
        ENSEIGNANT("enseignant", 5);

        private final String valeur;
        private final int maxEmprunts;

        TypeUtilisateur(String valeur, int maxEmprunts) {
            this.valeur = valeur;
            this.maxEmprunts = maxEmprunts;
        }

        public String getValeur() {
            return valeur;
        }

        public int getMaxEmprunts() {
            return maxEmprunts;
        }

        public static TypeUtilisateur fromString(String valeur) {
            for (TypeUtilisateur type : values()) {
                if (type.valeur.equalsIgnoreCase(valeur)) {
                    return type;
                }
            }
            return ETUDIANT;
        }
    }

    public Utilisateur() {
    }

    public Utilisateur(int idUtilisateur, String nom, String prenom, String matricule, TypeUtilisateur typeUtilisateur) {
        this.idUtilisateur = idUtilisateur;
        this.nom = nom;
        this.prenom = prenom;
        this.matricule = matricule;
        this.typeUtilisateur = typeUtilisateur;
    }

    public int getIdUtilisateur() {
        return idUtilisateur;
    }

    public void setIdUtilisateur(int idUtilisateur) {
        this.idUtilisateur = idUtilisateur;
    }

    public String getNom() {
        return nom;
    }

    public void setNom(String nom) {
        this.nom = nom;
    }

    public String getPrenom() {
        return prenom;
    }

    public void setPrenom(String prenom) {
        this.prenom = prenom;
    }

    public String getMatricule() {
        return matricule;
    }

    public void setMatricule(String matricule) {
        this.matricule = matricule;
    }

    public TypeUtilisateur getTypeUtilisateur() {
        return typeUtilisateur;
    }

    public void setTypeUtilisateur(TypeUtilisateur typeUtilisateur) {
        this.typeUtilisateur = typeUtilisateur;
    }

    public String getNomComplet() {
        return prenom + " " + nom;
    }

    @Override
    public String toString() {
        return getNomComplet() + " (" + matricule + ") - " + typeUtilisateur.getValeur();
    }
}

