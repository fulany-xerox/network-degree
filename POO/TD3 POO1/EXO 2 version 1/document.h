#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <iostream>
#include <cstring>
using namespace std;


class document
{
private:
    char* titre;
    char* mot_cle[10];
public:
    document(char*);
    ~document();
    document(const document& d);
    document& operator=(const document& d);
    bool contientMotCle(char* mot) const;
    void ajouterMotCle(int, char*);
    void afficher() const;
};


#endif
