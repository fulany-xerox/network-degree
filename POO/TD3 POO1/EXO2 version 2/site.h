#ifndef SITE_H
#define SITE_H
#include "document.h"

class site {
private:
    document* docs;
    int capacite;
    int nbDocs;

public:
    site(int cap = 100);
    site(const site& s);
    site& operator=(const site& s);
    ~site();

    void ajouter(const document& d);
    void supprimer(int index);
    void rechercher(char* mot) const;
    void afficher() const;
};

#endif
