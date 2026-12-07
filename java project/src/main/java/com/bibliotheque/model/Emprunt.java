package com.bibliotheque.model;

import java.time.LocalDate;

public class Emprunt {
    private int idEmprunt;
    private int idUtilisateur;
    private int idLivre;
    private LocalDate dateEmprunt;
    private LocalDate dateRetourPrevue;
    private LocalDate dateRetourEffective;
    private double penalite;
    private StatutEmprunt statut;

    public enum StatutEmprunt {
        EN_COURS("en_cours"),
        RETOURNE("retourne"),
        RETARDE("retarde");

        private final String valeur;

        StatutEmprunt(String valeur) {
            this.valeur = valeur;
        }

        public String getValeur() {
            return valeur;
        }

        public static StatutEmprunt fromString(String valeur) {
            for (StatutEmprunt statut : values()) {
                if (statut.valeur.equalsIgnoreCase(valeur)) {
                    return statut;
                }
            }
            return EN_COURS;
        }
    }

    public Emprunt() {
    }

    public Emprunt(int idEmprunt, int idUtilisateur, int idLivre, LocalDate dateEmprunt, 
                   LocalDate dateRetourPrevue, LocalDate dateRetourEffective, double penalite, StatutEmprunt statut) {
        this.idEmprunt = idEmprunt;
        this.idUtilisateur = idUtilisateur;
        this.idLivre = idLivre;
        this.dateEmprunt = dateEmprunt;
        this.dateRetourPrevue = dateRetourPrevue;
        this.dateRetourEffective = dateRetourEffective;
        this.penalite = penalite;
        this.statut = statut;
    }


    public int getIdEmprunt() {
        return idEmprunt;
    }

    public void setIdEmprunt(int idEmprunt) {
        this.idEmprunt = idEmprunt;
    }

    public int getIdUtilisateur() {
        return idUtilisateur;
    }

    public void setIdUtilisateur(int idUtilisateur) {
        this.idUtilisateur = idUtilisateur;
    }

    public int getIdLivre() {
        return idLivre;
    }

    public void setIdLivre(int idLivre) {
        this.idLivre = idLivre;
    }

    public LocalDate getDateEmprunt() {
        return dateEmprunt;
    }

    public void setDateEmprunt(LocalDate dateEmprunt) {
        this.dateEmprunt = dateEmprunt;
    }

    public LocalDate getDateRetourPrevue() {
        return dateRetourPrevue;
    }

    public void setDateRetourPrevue(LocalDate dateRetourPrevue) {
        this.dateRetourPrevue = dateRetourPrevue;
    }

    public LocalDate getDateRetourEffective() {
        return dateRetourEffective;
    }

    public void setDateRetourEffective(LocalDate dateRetourEffective) {
        this.dateRetourEffective = dateRetourEffective;
    }

    public double getPenalite() {
        return penalite;
    }

    public void setPenalite(double penalite) {
        this.penalite = penalite;
    }

    public StatutEmprunt getStatut() {
        return statut;
    }

    public void setStatut(StatutEmprunt statut) {
        this.statut = statut;
    }

    public boolean estRetarde() {
        if (statut == StatutEmprunt.RETOURNE) {
            return false;
        }
        return LocalDate.now().isAfter(dateRetourPrevue);
    }

    public long calculerJoursRetard() {
        if (dateRetourEffective != null) {
            return java.time.temporal.ChronoUnit.DAYS.between(dateRetourPrevue, dateRetourEffective);
        }
        if (estRetarde()) {
            return java.time.temporal.ChronoUnit.DAYS.between(dateRetourPrevue, LocalDate.now());
        }
        return 0;
    }
}

