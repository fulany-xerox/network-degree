package com.bibliotheque.model;

import java.time.LocalDate;

public class Reservation {
    private int idReservation;
    private int idUtilisateur;
    private int idLivre;
    private LocalDate dateReservation;
    private LocalDate dateExpiration;
    private StatutReservation statut;

    public enum StatutReservation {
        EN_ATTENTE("en_attente"),
        CONFIRMEE("confirmee"),
        ANNULEE("annulee"),
        EXPIREE("expiree");

        private final String valeur;

        StatutReservation(String valeur) {
            this.valeur = valeur;
        }

        public String getValeur() {
            return valeur;
        }

        public static StatutReservation fromString(String valeur) {
            for (StatutReservation statut : values()) {
                if (statut.valeur.equalsIgnoreCase(valeur)) {
                    return statut;
                }
            }
            return EN_ATTENTE;
        }
    }

    public Reservation() {
    }

    public Reservation(int idReservation, int idUtilisateur, int idLivre, 
                      LocalDate dateReservation, LocalDate dateExpiration, StatutReservation statut) {
        this.idReservation = idReservation;
        this.idUtilisateur = idUtilisateur;
        this.idLivre = idLivre;
        this.dateReservation = dateReservation;
        this.dateExpiration = dateExpiration;
        this.statut = statut;
    }

    public int getIdReservation() {
        return idReservation;
    }

    public void setIdReservation(int idReservation) {
        this.idReservation = idReservation;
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

    public LocalDate getDateReservation() {
        return dateReservation;
    }

    public void setDateReservation(LocalDate dateReservation) {
        this.dateReservation = dateReservation;
    }

    public LocalDate getDateExpiration() {
        return dateExpiration;
    }

    public void setDateExpiration(LocalDate dateExpiration) {
        this.dateExpiration = dateExpiration;
    }

    public StatutReservation getStatut() {
        return statut;
    }

    public void setStatut(StatutReservation statut) {
        this.statut = statut;
    }

    public boolean estExpiree() {
        if (dateExpiration == null) {
            return false;
        }
        return LocalDate.now().isAfter(dateExpiration);
    }
}

