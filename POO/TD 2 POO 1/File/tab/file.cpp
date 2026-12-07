#include "file.h"
File::File(int N)
{
    cout<<"Appel du constructeur  "<<this<<endl;
    taille = 0;
    MAX = N;
    tab = new int[N];
    if (!tab)
        exit(-1);
}
bool File::est_vide() const
{
    return taille == 0;
}

File::~File()
{
    cout<<"Appel du destructeur "<<this<<endl;
    delete tab;
}


void File::enfiler(int val)
{
    if (taille == MAX)
    {
        cout << "la file est pleine " << endl;
        return;
    }
    tab[taille++] = val;
}

void File::defiler()
{
    if (est_vide())
    {
        cout << "Erreur: File vide " << endl;
        return;
    }

    for(int i= 0;i<taille-1;i++)
        tab[i]=tab[i+1];
    taille--;
}

int File::tete() const
{
    if (est_vide())
    {
        cout<<"La file est vide :"<<endl;
    }
    return tab[0];
}

File& File::operator=(File &F)
{
    cout<<"Appel de l'operateur d'affectation "<<endl;
    if (this == &F)
        return *this;

    delete tab;
    tab = new int[F.MAX];
    MAX= F.MAX;
    taille=0;

    File tmp(F.MAX);


    while (!F.est_vide())
    {
        tmp.enfiler(F.tete());
        enfiler(F.tete());
        F.defiler();
    }
    while (!tmp.est_vide())
    {
        F.enfiler(tmp.tete());
        tmp.defiler();
    }
    return *this;
}
File::File(File& F)
{
    cout<<"Appel du constructeur de copie "<<this<<endl;
    MAX = F.MAX;
    taille = 0;
    tab = new int[MAX];


    File tmp(F.MAX);

    while (!F.est_vide()) {
        tmp.enfiler(F.tete());
        enfiler(F.tete());
        F.defiler();
    }

    while (!tmp.est_vide()) {
        F.enfiler(tmp.tete());   // restaure 'F'
        tmp.defiler();
    }
}

void File::afficher()
{

    File F(MAX);

    while (!est_vide())
    {
        cout << tete()<<" |";
        F.enfiler(tete());
        defiler();
    }


    while (!F.est_vide())
    {    enfiler(F.tete());
        F.defiler();
    }

    cout << endl;
}


int simulation_guichet() {
    int nb_clients;
    cout << "Combien de clients vont entrer dans la file ? ";
    cin >> nb_clients;

    File file_clients(nb_clients);


    for (int i = 1; i <= nb_clients; i++) {
        file_clients.enfiler(i);
        cout << "Client " << i << " entre dans la file." << endl;
        file_clients.afficher();
    }

    cout << "\n--- Démarrage du service au guichet ---\n" << endl;

    int clients_servis = 0;


    while (!file_clients.est_vide()) {
        cout << "Service en cours du client " << file_clients.tete() << "..." << endl;
        file_clients.defiler();
        file_clients.afficher();
        clients_servis++;
    }

    cout << "\nTous les clients ont été servis." << endl;
    cout << "Nombre total de clients servis : " << clients_servis << endl;

    return clients_servis;
}




























/*#include "File.h"
 *
 * File::File(int N) {
 *    MAX = N;
 *    tab = new int[MAX];
 *    debut = 0;
 *    fin = 0;
 * }
 *
 * File::~File() {
 *    delete[] tab;
 * }
 *
 * File::File(const File& autre) {
 *    MAX = autre.MAX;
 *    tab = new int[MAX];
 *    debut = autre.debut;
 *    fin = autre.fin;
 *    for (int i = debut; i < fin; i++)
 *        tab[i % MAX] = autre.tab[i % MAX];
 * }
 *
 * void File::enfiler(int val) {
 *    if ((fin + 1) % MAX == debut) {
 *        cout << "File pleine. Impossible d'enfiler " << val << endl;
 *        return;
 *    }
 *    tab[fin] = val;
 *    fin = (fin + 1) % MAX;
 * }
 *
 * void File::defiler() {
 *    if (est_vide()) {
 *        cout << "File vide. Impossible de défiler." << endl;
 *        return;
 *    }
 *    debut = (debut + 1) % MAX;
 * }
 *
 * int File::tete() const {
 *    if (est_vide()) {
 *        cout << "File vide. Pas de tête." << endl;
 *        return -1;
 *    }
 *    return tab[debut];
 * }
 *
 * bool File::est_vide() const {
 *    return debut == fin;
 * }
 *
 * void File::afficher() const {
 *    if (est_vide()) {
 *        cout << "File vide." << endl;
 *        return;
 *    }
 *    cout << "Contenu de la file : ";
 *    for (int i = debut; i != fin; i = (i + 1) % MAX) {
 *        cout << tab[i] << " ";
 *    }
 *    cout << endl;
 * }
 *
 * File& File::operator=(const File& autre) {
 *    if (this == &autre)
 *        return *this;
 *
 *    delete[] tab;
 *    MAX = autre.MAX;
 *    tab = new int[MAX];
 *    debut = autre.debut;
 *    fin = autre.fin;
 *
 *    for (int i = debut; i != fin; i = (i + 1) % MAX)
 *        tab[i] = autre.tab[i];
 *
 *    return *this;
 * }
 *
