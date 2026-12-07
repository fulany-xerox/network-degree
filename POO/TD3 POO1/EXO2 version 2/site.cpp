#include <iostream>
#include "site.h"
using namespace std;

site::site(int cap) {
    capacite = cap;
    docs = new document[capacite];
    nbDocs = 0;
}

site::site(const site& s) {
    capacite = s.capacite;
    nbDocs = s.nbDocs;
    docs = new document[capacite];
    for (int i = 0; i < nbDocs; i++)
        docs[i] = s.docs[i];  // appel de operator=
}

site& site::operator=(const site& s) {
    if (this != &s) {
        delete[] docs;
        capacite = s.capacite;
        nbDocs = s.nbDocs;
        docs = new document[capacite];
        for (int i = 0; i < nbDocs; i++)
            docs[i] = s.docs[i];  // operator=
    }
    return *this;
}

site::~site() {
    delete[] docs;
}

void site::ajouter(const document& d) {
    if (nbDocs < capacite) {
        docs[nbDocs] = d;  // appel à operator=
        nbDocs++;
    } else {
        cout << "Capacité maximale atteinte." << endl;
    }
}

void site::supprimer(int index) {
    if (index >= 0 && index < nbDocs) {
        for (int i = index; i < nbDocs - 1; i++) {
            docs[i] = docs[i + 1];
        }
        nbDocs--;
    }
}

void site::rechercher(char* mot) const {
    bool trouve = false;
    for (int i = 0; i < nbDocs; i++) {
        if (docs[i].contientMotCle(mot)) {
            cout << "Mot-clé trouvé dans le document " << i + 1 << ":" << endl;
            docs[i].afficher();
            trouve = true;
        }
    }
    if (!trouve)
        cout << "Mot-clé non trouvé." << endl;
}

void site::afficher() const {
    for (int i = 0; i < nbDocs; i++) {
        cout << "Document " << i + 1 << " : " << endl;
        docs[i].afficher();
        cout << endl;
    }
}
