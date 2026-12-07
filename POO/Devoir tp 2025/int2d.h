#ifndef INT2D_H
#define INT2D_H

#include <iostream>
#include <iomanip>
using namespace std;


class int2d {

    int nlig;
    int ncol;
    int *adr;

public:
    int2d(int , int );
    ~int2d();
    int& operator()(int , int );
    int getLigne() const { return nlig; }
    int getColonne() const { return ncol; }
};

#endif
