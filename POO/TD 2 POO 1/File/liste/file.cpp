#include "File.h"
File::File()
{
    cout<<"Appel du constructeur d'adresse "<<this<<endl;
    tete = NULL;
}

// Destructeur
File::~File()
{
    cout<<"Appel du destructeur d'adresse "<<this<<endl;

    while (!est_vide())
    {
        defiler();
    }
}

// Empile un élément
void File::emfiler(int val)
{
    Noeud *nouveau = new Noeud;

    if (!nouveau)
        exit(1);
    nouveau->valeur = val;
    nouveau->suivant=NULL;
    if(!tete) {
        tete=nouveau;
    }

    else
    {
        nouveau->suivant=tete;
        Noeud * tmp = tete ;
        while(tmp->suivant)
            tmp=tmp->suivant;
        tmp->suivant=nouveau;
    }
}

void File::defiler()
{
    if (est_vide())
    {
        throw runtime_error("Erreur : La pile vide !");
    }
    // int val = sommet->valeur;
    Noeud *tmp = tete;
    tete = tete->suivant;
    delete tmp;
}

int File::tete() const {
    if (tete == NULL) {
        throw runtime_error("Erreur : la pile est vide (aucun sommet).");
    }
    return tete->valeur;
}


// Vérifie si la pile est vide
bool File::est_vide() const
{
    return tete == NULL;
}

File File::operator=(const File &autre)
{
    if (&autre == this)
        return *this;
    tete=NULL;

    File temp = autre;
    while (!temp.est_vide())
    {
        empiler(temp.tete());
        temp.depiler();
    }

    return *this;
}

File::File(const File& autre)  {

    cout<<"Appel du constructeur de copie d'adresse "<<this<<endl;

    tete=NULL;
    File temporaire;

    Noeud* courant = autre.tete;
    while (courant != NULL) {
        temporaire.emfiler(courant->valeur);  // Inverse l'ordre
        courant = courant->suivant;
    }

    while (!temporaire.est_vide()) {
        emfiler(temporaire.tete());         // Restaure l'ordre
        temporaire.defiler();
    }
}


// Affiche toute la pile
void File::afficher() const
{
    if (est_vide())
    {
        cout << "Pile vide " << endl;
        return;
    }
    File tmp = *this;
    cout << "Pile:  ";
    while (!tmp.est_vide())
    {
        cout << tmp.tete() << " |";
        tmp.defiler();
    }
    cout << endl;
}


int evaluer_expression(const char* expr) {
    File p;
    int res;
    int i = 0;
    char c;

    while ((c = expr[i]) != '\0') {
        if (c == ' ') {
            i++;
        }
        else{

            if (c >='0' && c <= '9') {
                p.emfiler(c-'0');
                i++;
            }
            else {
                int b = p.tete(); p.defiler();
                int a = p.tete(); p.defiler();

                if (c == '+')      res = a + b;
                else if (c == '-') res = a - b;
                else if (c == '*') res = a * b;
                else if (c == '/') res = a / b;

                p.emfiler(res);
                i++;
            }
        }

    }

    return res;

}
