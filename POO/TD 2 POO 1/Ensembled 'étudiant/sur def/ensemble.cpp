#include "ensemble.h"
#include <iostream>
#include <string>

Ensemble_Etu::Ensemble_Etu(int taille) {
    cout<<"Appel du constructeur d'adress="<<this<<endl;
    Max = taille;
    courant = 0;
    Ens = new Etudiant[Max];
}


Ensemble_Etu::~Ensemble_Etu() {
    cout<<"Appel du destructeur d'adress="<<this<<endl;
    delete[] Ens;
}


Ensemble_Etu::Ensemble_Etu(const Ensemble_Etu& autre) {
    cout<<"Appel du constructeur de recopie d'adress="<<this<<endl;
    Max = autre.Max;
    courant = 0;
    Ens = new Etudiant[Max];


    for (int i = 0; i < autre.cardinal(); i++) {
        Ens[i] = autre.Ens[i];
    }
}


int Ensemble_Etu::cardinal() const {
    return courant;
}


Ensemble_Etu& Ensemble_Etu::operator<<(const Etudiant& e) {
    if (courant >= Max) {
        cout << "Ensemble plein, impossible d'ajouter un nouvel étudiant." << endl;
        return *this;
    }

    if (contient(e.code)) {
        cout << "Un étudiant avec le code " << e.code << " existe déjà." << endl;
        return *this;
    }

    Ens[courant] = e;
    courant++;
    return *this;
}


Ensemble_Etu& Ensemble_Etu::operator>>(const string& code) {
    int pos = (*this) % code;

    if (pos == -1) {
        cout << "Étudiant avec code " << code << " non trouvé." << endl;
        return *this;
    }


    for (int i = pos; i < courant - 1; i++) {
        Ens[i] = Ens[i + 1];
    }

    courant--;
    return *this;
}


int Ensemble_Etu::operator%(const string& code) const {
    for (int i = 0; i < courant; i++) {
        if (Ens[i].code == code) {
            return i;
        }
    }
    return -1;
}


Ensemble_Etu Ensemble_Etu::operator+(const Ensemble_Etu& e) const {
    Ensemble_Etu resultat(Max + e.Max);

    for (int i = 0; i < courant; i++) {
        resultat << Ens[i];
    }

    for (int i = 0; i < e.courant; i++) {
        resultat << e.Ens[i];
    }

    return resultat;
}

Ensemble_Etu Ensemble_Etu::operator*(const Ensemble_Etu& e) const {
    Ensemble_Etu resultat(Max < e.Max ? Max : e.Max);

    for (int i = 0; i < courant; i++) {
        if (e % Ens[i].code != -1) {
            resultat << Ens[i];
        }
    }

    return resultat;
}


Ensemble_Etu& Ensemble_Etu::operator=(const Ensemble_Etu& e) {
    if (this == &e) {
        return *this;
    }

    delete[] Ens;

    Max = e.Max;
    courant = e.courant;
    Ens = new Etudiant[Max];

    for (int i = 0; i < courant; i++) {
        Ens[i] = e.Ens[i];
    }

    return *this;
}


void Ensemble_Etu::ajout(const string& universite , const string& code, const string& nom, const string& prenom,
                         const string& ufr, const string& date_naiss, const string& description, const string& adress_mail, const string& date_delivrance, const string& INE, const string& annee_academique, const string& filiere, const string& type_de_filiere, const string& nationalite, const string& crous, const string& important){
    Etudiant e;
    e.universite=universite;
    e.code = code;
    e.nom = nom;
    e.prenom = prenom;
    e.ufr = ufr;
    e.date_naiss = date_naiss;
    e.description = description;
    e.adress_mail=adress_mail;
    e.date_delivrance=date_delivrance;
    e.INE=INE;
    e.annee_academique=annee_academique;
    e.filiere=filiere;
    e.type_de_filiere=type_de_filiere;
    e.nationalite=nationalite;
    e.crous=crous;
    e.important=important;

    *this << e;
                         }


                void Ensemble_Etu::suprimer(const string& code) {
                             *this >> code;
                         }


                         bool Ensemble_Etu::contient(const string& code) const {
                             return (*this) % code != -1;
                         }

                        int Ensemble_Etu::somme(const string& ufr) const {
                             int count = 0;

                             for (int i = 0; i < courant; i++) {
                                 if (Ens[i].ufr == ufr) {
                                     count++;
                                 }
                             }

                             return count;
                         }

                        void Ensemble_Etu::afficher() const {
                             if (courant == 0) {
                                 cout << "Ensemble vide." << endl;
                                 return;
                             }

                             cout << "Liste des étudiants (" << courant << "):" << endl;
                             for (int i = 0; i < courant; i++) {
                                 cout << "Étudiant " << i + 1 << ":" << endl;
                                 cout << Ens[i];
                             }
                         }


                         void Ensemble_Etu::init() {
                             courant = 0;
                         }

                         bool Ensemble_Etu::existe() const {
                             return courant < cardinal();
                         }

                         Etudiant Ensemble_Etu::prochain() {
                             if (courant < cardinal()) {
                                 return Ens[courant++];
                             }
                             return Etudiant();
                         }

                         ostream& operator<<(ostream& os, const Etudiant& e) {
                             os << "universite " os <<e.universite<< endl;
                             os << "  Code: " << e.code << endl;
                             os << "  Nom: " << e.nom << endl;
                             os << "  Prénom: " << e.prenom << endl;
                             os << "  UFR: " << e.ufr << endl;
                             os << "  Date de naissance: " << e.date_naiss << endl;
                             os << "  Description: " << e.description << endl;
                             os<< "adress_mail: "<<e.adress_mail<<endl;
                             os<<"date_delivrance"<<e.date_delivrance<<endl;
                             os << endl;
                             return os;
                         }
