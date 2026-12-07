#ifndef RECTANGLE_H_INCLUDED
#define RECTANGLE_H_INCLUDED

#include <iostream>
#include <iomanip>

using namespace std;

class Rectangle{
private:
    unsigned int Larg;
    unsigned int Haut;
public:
    Rectangle(unsigned int=0 ,unsigned int=0 );
    ~Rectangle();
    unsigned int GetLargeur() const;
    unsigned int GetHauteur () const;
    unsigned int perimetre() const ;
    unsigned int surface() const;
    void SetLargeur (unsigned int ) ;
    void SetHauteur (unsigned int) ;
    bool operator==(const Rectangle& ) const;
    friend ostream& operator<<(ostream&, const Rectangle&);

};
    void dessiner_rectangle(Rectangle&);

#endif
