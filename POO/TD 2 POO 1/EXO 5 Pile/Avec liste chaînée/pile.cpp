#include "pile.h"

Pile::Pile(){
    cout << "Appel du constructeur: adr = " << this << endl;
    tete=NULL;
}

Pile::Pile(const Pile& p) {
    cout << "Appel du constructeur de copie: adr = " << this << endl;

    tete = NULL;
    Pile tmp;

    Noeud* courant=p.tete;
    while(courant!=NULL){
        tmp.empiler(courant->val);
        courant=courant->suivant;
    }
    while(!tmp.est_vide()){
        empiler(tmp.sommet());
        tmp.depiler();
    }
}



Pile::~Pile(){
    cout<<"Appel du destructeur d'address=" <<this<<endl;
    while(!est_vide())
        depiler();
}

void Pile::empiler(int e){
    Noeud* t=new Noeud;
    if(!t) exit(-1);
    t->val=e;

    if(est_vide()){
        tete=t;
        tete->suivant=NULL;
    }
    else{
        t->suivant=tete;
        tete=t;
    }

}

void Pile::depiler(){
    if( est_vide() ) {
        cout<<"Il n'y a plus d'element à supprimer !! la Pile est vide ."<<endl;
        return;
    }
    Noeud* tmp=tete;
    tete=tete->suivant;
    delete tmp;
}

int Pile::sommet() const{
    return tete->val;
}

bool Pile::est_vide() const{
    if (tete==NULL)
        return true;
    else
    return false;
}

void Pile::afficher() const
{
    if (est_vide())
    {
        cout << "Pile vide " << endl;
        return;
    }
    Pile tmp = *this;

    while (!tmp.est_vide())
    {
        cout << tmp.sommet() << " /";
        tmp.depiler();
    }
    cout<<endl;
}
/*
void afficher(Pile P){
    while(!p.est_vide()){
        cout<<P.sommet()<<"/";
        P.depiler();
        }
}
*/

/*
Pile& Pile::operator=(const Pile& p){
    if (this == &p)
        return *this;
    tete=NULL;

    Pile temp = p; // appel du constructeur de copie
    while (!temp.est_vide())
    {
        empiler(temp.sommet());
        temp.depiler();
    }

    return *this;
}*/


Pile& Pile::operator=(const Pile& p) {
    if (this == &p)
        return *this;

    while (!est_vide()) {
        depiler();
    }
    Pile temp1 = p;
    Pile temp2;

    while (!temp1.est_vide()) {
        temp2.empiler(temp1.sommet());
        temp1.depiler();
    }

    while (!temp2.est_vide()) {
        empiler(temp2.sommet());
        temp2.depiler();
    }

    return *this;
}



int evaluer_expression(const char* expr) {
    Pile p;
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
                int b = p.sommet(); p.depiler();
                int a = p.sommet(); p.depiler();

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

















