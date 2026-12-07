#ifndef DOCUMENT_H
#define DOCUMENT_H

class document {
private:
    char* titre;
    char* mot_cle[10];

public:
    document();
    document(const document& d);
    document& operator=(const document& d);
    ~document();
    void setTitre(char* t); // fonction pour modifier le titre
    void ajouterMotCle(int index, char* mot);
    bool contientMotCle(char* mot) const;
    void afficher() const;
};

#endif
