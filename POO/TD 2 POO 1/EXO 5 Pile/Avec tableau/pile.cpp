#include "pile.h"
// #include <unistd.h>
Pile::Pile(int N) {
    tab=new int[N];
    sommet=0;
    MAX=N;
    cout<<"Appel du constructeur d'adress= "<<this<<endl;
}


Pile::~Pile(){
    cout<<"Appel du destructeur d'adress= "<<this<<endl;
    if(!est_vide())
        depiler();
    delete[] tab;
}


Pile::Pile(Pile& p){
    cout<< "\n Appel du constructeur de copie d'adress= "<<this<<endl;
    cout<< "\n"<<endl;
    int k;
    sommet=0;
    MAX=p.MAX;
    tab=new int[MAX];
    Pile tmp(p.MAX);
    while(!p.est_vide()){
        k=p.get_sommet();
        p.depiler();
        tmp.empiler(k);
    }
    while(!tmp.est_vide()){

        k=tmp.get_sommet();
        tmp.depiler();
        p.empiler(k);
        empiler(k);
    }
}


void Pile::empiler(int x){
    if(sommet<MAX){
        tab[sommet]=x;
        sommet++;
    }
    else
        cout<<"La pile est pleine"<<endl;
}

void Pile::depiler(){
    if(!est_vide())
        sommet--;
    else
        cout<<"Pile vide"<<endl;
}


int Pile::get_sommet() const{
    if(!est_vide())
        return tab[sommet-1];
    else
    return -1;
}

bool Pile::est_vide() const{
    if(sommet==0)
        return true;
    else
        return false;
}

Pile& Pile::operator=( Pile& p) {
    if (this == &p) return *this;

    delete[] tab;

    MAX=p.MAX;
    tab = new int[MAX];
    sommet = 0;
    Pile tmp(MAX);
    Pile copie=p;
    while(!copie.est_vide())
        {
          tmp.empiler(copie.get_sommet());
          copie.depiler();
        }
        while(!tmp.est_vide())
        {
            empiler(tmp.get_sommet());
            tmp.depiler();
        }

    return *this;
}


/*void Pile::afficher() const {
    if (est_vide()) {
        cout<< "La pile est vide."<<endl;
        return;
    }

    cout <<"Contenu de la pile (du sommet vers le bas) : ";
    for (int i = sommet - 1; i >= 0; i--) {
        cout<< tab[i] << "/";
    }
   cout<<endl;
}*/

void Pile::afficher() {
    Pile p(MAX);
    while(!est_vide()){
            cout<<get_sommet()<<" / ";
            p.empiler(get_sommet());
            depiler();
    }
    while(!p.est_vide())
    {
        empiler(p.get_sommet());
        p.depiler();
    }
    cout<<endl;
}

int evaluer_expression(const char* expr) {
    Pile p(30);
    int res=0;
    int i = 0;
    char c;

    while ((c = expr[i]) != '\0') {
        if (c == ' ') {
            i++;
        }
        else{

        if (c >= '0' && c <= '9') {
            p.empiler(c-'0');
            i++;
        }
        else {
            int b = p.get_sommet(); p.depiler();
            int a = p.get_sommet(); p.depiler();

            if (c == '+')      res = b + a;
            else if (c == '-') res = b - a;
            else if (c == '*') res =a * b;
            else if (c == '/') res =a / b;

            p.empiler(res);
            i++;
        }
    }

    }

    return res;

}



bool estOperateur(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

int priorite(char operateur) {
    if (operateur == '+' || operateur == '-') return 1;
    if (operateur == '*' || operateur == '/') return 2;
    return 0;
}


string infixeVersPostfixe(const char* expr) {
    Pile p(100);
    string resultat = "";  // Au lieu d'afficher, je stocke
    char nombre[20];
    int i = 0;

    while (expr[i] != '\0') {
        if (expr[i] >= '0' && expr[i] <= '9') {
            int j = 0;
            while (expr[i] >= '0' && expr[i] <= '9') {
                nombre[j++] = expr[i++];
            }
            nombre[j] = '\0';
            resultat += nombre;
            resultat += " ";
            continue;
        }

        if (expr[i] == '(') {
            p.empiler('(');
        }
        else if (expr[i] == ')') {
            while (!p.est_vide() && p.get_sommet() != '(') {
                resultat += (char)p.get_sommet();
                resultat += " ";
                p.depiler();
            }
            if (!p.est_vide()) p.depiler();
        }
        else if (estOperateur(expr[i])) {
            while (!p.est_vide() && priorite(p.get_sommet()) >= priorite(expr[i])) {
                resultat += (char)p.get_sommet();
                resultat += " ";
                p.depiler();
            }
            p.empiler(expr[i]);
        }
        i++;
    }

    while (!p.est_vide()) {
        resultat += p.get_sommet();
        resultat += " ";
        p.depiler();
    }

    return resultat;
}

int calculer_infixe(const char* expr_infixe) {
    cout << "Expression infixée : " << expr_infixe << endl;

    string postfixe = infixeVersPostfixe(expr_infixe);
    cout << "Expression postfixée : " << postfixe << endl;

    int resultat = evaluer_expression(postfixe.c_str());
    cout << "Résultat : " << resultat << endl;

    return resultat;
}









































/*Pile::Pile(const Pile& p) {
 *    cout<< "Appel du constructeur de copie d'adress= "<<this<<endl;
 *    MAX=p.MAX;
 *    tab = new int[MAX];
 *    sommet = p.sommet;
 *
 *    for (int i = 0; i < sommet; i++) {
 *        tab[i] = p.tab[i];
 *    }
 * }*/


/* Tout juste après tmmp.depiler() }
 * sommet=p.sommet; int i=sommet -1; int j=0;
 * while(i>=0 ){
 * tab[j]=p.tab[i--];
 * j++;
 } */












/*void afficher_pile_graphique(const int* tab, int sommet) {
    cout << "Contenu graphique de la pile (du sommet vers le bas) :" << endl;
    for (int i = sommet - 1; i >= 0; i--) {
        for (int j = 0; j < tab[i]; j++) {
            cout << "*";
            sleep(1);
        }
        cout << " (" << tab[i] << ")" << endl;
    }
    cout << "-------------------" << endl;
}*/











