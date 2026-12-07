#ifndef FILE_INCLUDED
#define FILE_INCLUDED

#include <iostream>
using namespace std;

class File{
private:
    int *tab;
    int taille;
    int MAX;

public:
    File(int N);
    ~File();
    File(File &);
    void enfiler(int);
    void defiler();
    int tete() const;
    bool est_vide() const;
    void afficher();
    File& operator=(File &autre);

};

int simulation_guichet();
#endif






















/*#ifndef FILE_INCLUDED
 * #define FILE_INCLUDED
 *
 * #include <iostream>
 * using namespace std;
 *
 * class File {
 * private:
 *    int* tab;
 *    int MAX;
 *    int debut;  // position du premier élément
 *    int fin;    // position de l’emplacement libre pour prochain
 *
 * public:
 *    File(int N);
 *    ~File();
 *    File(const File&); // constructeur de copie
 *    void enfiler(int);
 *    void defiler();
 *    int tete() const;
 *    bool est_vide() const;
 *    void afficher() const;
 *    File& operator=(const File& autre);
 * };
 *
 * int simulation_guichet(); // déclaration de la fonction demandée
 *
 * #endif
 *
