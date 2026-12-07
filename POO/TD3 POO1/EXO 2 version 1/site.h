#ifndef SITE_H
#define SITE_H

#include "document.h"
using namespace std;

class site
{
private:
    document* liste;
public:
    site();
    site(site&);
    ~site();
    void ajouter(document);
    void supprimer(document);
    bool rechercher(char* m_cle);
};


#endif
