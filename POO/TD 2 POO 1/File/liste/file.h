#include  <iostream>
#include  <stdexcept>

using namespace std;

struct Noeud {
    int valeur;
    Noeud * suivant;
};

class File{
private:
    Noeud* tete;

public:
    File();
    ~File();
    void emfiler(int );
    void defiler();
    int tete()const;
    bool est_vide()const;
    void afficher();
    File operator=(const File &autre);
    File(const File & autre);
};

















int evaluer_expression(const char* expr);

