#include <iostream>
#include <cstring>
#include "document.h"
using namespace std;

document::document() {
    titre = nullptr;
    for (int i = 0; i < 10; ++i)
        mot_cle[i] = nullptr;
}

void document::setTitre(char* t) {
    if (titre) delete[] titre;
    titre = new char[strlen(t) + 1];
    strcpy(titre, t);
}

document::document(const document& d) {
    titre = new char[strlen(d.titre) + 1];
    strcpy(titre, d.titre);
    for (int i = 0; i < 10; i++) {
        if (d.mot_cle[i]) {
            mot_cle[i] = new char[strlen(d.mot_cle[i]) + 1];
            strcpy(mot_cle[i], d.mot_cle[i]);
        } else {
            mot_cle[i] = nullptr;
        }
    }
}

document& document::operator=(const document& d) {
    if (this != &d) {
        delete[] titre;
        titre = new char[strlen(d.titre) + 1];
        strcpy(titre, d.titre);

        for (int i = 0; i < 10; i++) {
            if (mot_cle[i]) {
                delete[] mot_cle[i];
                mot_cle[i] = nullptr;
            }
            if (d.mot_cle[i]) {
                mot_cle[i] = new char[strlen(d.mot_cle[i]) + 1];
                strcpy(mot_cle[i], d.mot_cle[i]);
            }
        }
    }
    return *this;
}

document::~document() {
    delete[] titre;
    for (int i = 0; i < 10; i++) {
        if (mot_cle[i]) {
            delete[] mot_cle[i];
            mot_cle[i] = nullptr;
        }
    }
}

void document::ajouterMotCle(int index, char* mot) {
    if (index >= 0 && index < 10) {
        if (mot_cle[index]) delete[] mot_cle[index];
        mot_cle[index] = new char[strlen(mot) + 1];
        strcpy(mot_cle[index], mot);
    }
}

bool document::contientMotCle(char* mot) const {
    for (int i = 0; i < 10; i++) {
        if (mot_cle[i] && strcmp(mot_cle[i], mot) == 0)
            return true;
    }
    return false;
}

void document::afficher() const {
    cout << "Titre : " << (titre ? titre : "Sans titre") << endl;
    cout << "Mots-clés : ";
    bool vide = true;
    for (int i = 0; i < 10; i++) {
        if (mot_cle[i]) {
            cout << mot_cle[i] << " ";
            vide = false;
        }
    }
    if (vide) cout << "Aucun";
    cout << endl;
}
