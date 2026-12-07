#include "ensemble.h"
#include <iostream>
#include <string>

// Constructeur avec taille maximale
Ensemble_Etu::Ensemble_Etu(int taille) {
    cout<<"Appel du Constructeur d'adress="<<this<<endl;
    Max = taille;
    Ens = new Etudiant[Max];
    courant = 0;
}

// Constructeur de copie
Ensemble_Etu::Ensemble_Etu(const Ensemble_Etu& autre) {
    cout<<"Appel du Constructeur de copie d'adress="<<this<<endl;
    Max = autre.Max;
    courant = autre.courant;
    Ens = new Etudiant[Max];

    // Copie des données
    for (int i = 0; i < courant; i++) {
        Ens[i] = autre.Ens[i]; // Les string se copient automatiquement
    }
}

// Destructeur
Ensemble_Etu::~Ensemble_Etu() {
    // Libération du tableau (les string se détruisent automatiquement)
    cout<<"Appel du destructeur d'adress="<<this<<endl;
    delete[] Ens;
}

// Retourne le nombre d'étudiants dans l'ensemble
int Ensemble_Etu::cardinal() {
    return courant;
}

// Ajoute un étudiant à l'ensemble
void Ensemble_Etu::ajout(const string& code, const string& nom, const string& prenom,
                         const string& ufr, const string& date_naiss, const string& description) {
    // Vérifier si l'ensemble est plein
    if (courant >= Max) {
        cout << "Ensemble plein, impossible d'ajouter un nouvel étudiant." << endl;
        return;
    }

    // Vérifier si l'étudiant existe déjà
    if (contient(code)) {
        cout << "Un étudiant avec ce code existe déjà." << endl;
        return;
    }

    // Ajout des données (affectation directe avec string)
    Ens[courant].code = code;
    Ens[courant].nom = nom;
    Ens[courant].prenom = prenom;
    Ens[courant].ufr = ufr;
    Ens[courant].date_naiss = date_naiss;
    Ens[courant].description = description;

    // Incrémenter le compteur
    courant++;
                         }

// Supprime un étudiant de l'ensemble
void Ensemble_Etu::suprimer(const string& code) {
// Recherche de l'étudiant
                             int index = -1;
                             for (int i = 0; i < courant; i++) {
                                 if (Ens[i].code == code) {
                                     index = i;
                                     break;
                                 }
                             }

                             // Si l'étudiant n'existe pas
                             if (index == -1) {
                                 cout << "Étudiant non trouvé." << endl;
                                 return;
                             }

                             // Décalage des éléments
                             for (int i = index; i < courant - 1; i++) {
                                 Ens[i] = Ens[i + 1];
                             }

                             // Décrémenter le compteur
                             courant--;
                         }

                         // Vérifie si un étudiant existe dans l'ensemble
                         bool Ensemble_Etu::contient(const string& code) {
                             for (int i = 0; i < courant; i++) {
                                 if (Ens[i].code == code) {
                                     return true;
                                 }
                             }
                             return false;
                         }

                         // Opérateur d'affectation
                         Ensemble_Etu& Ensemble_Etu::operator=(const Ensemble_Etu& autre) {
                             // Vérification d'auto-affectation
                             if (this == &autre) {
                                 return *this;
                             }

                             // Libération de la mémoire existante
                             delete[] Ens;

                             // Allocation et copie
                             Max = autre.Max;
                             courant = autre.courant;
                             Ens = new Etudiant[Max];

                             // Copie des données
                             for (int i = 0; i < courant; i++) {
                                 Ens[i] = autre.Ens[i]; // Les string se copient automatiquement
                             }

                             return *this;
                         }

                         // Affiche tous les étudiants de l'ensemble
                         void Ensemble_Etu::afficher() const {
                             if (courant == 0) {
                                 cout << "Ensemble vide." << endl;
                                 return;
                             }

                             cout << "Liste des étudiants (" << courant << "):" << endl;
                             for (int i = 0; i < courant; i++) {
                                 cout << "Étudiant " << i + 1 << ":" << endl;
                                 cout << "  Code: " << Ens[i].code << endl;
                                 cout << "  Nom: " << Ens[i].nom << endl;
                                 cout << "  Prénom: " << Ens[i].prenom << endl;
                                 cout << "  UFR: " << Ens[i].ufr << endl;
                                 cout << "  Date de naissance: " << Ens[i].date_naiss << endl;
                                 cout << "  Description: " << Ens[i].description << endl;
                                 cout << endl;
                             }
                         }
