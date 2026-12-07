#include "int2d.h"


int main() {
    int2d m(5,4);


    for (int i = 0; i < m.getLigne(); i++) {
        for (int j = 0; j < m.getColonne(); j++) {
            m(i, j) = i * 5 + j;
        }
    }


    for (int i = 0; i < m.getLigne(); i++) {
        for (int j = 0; j < m.getColonne(); j++) {
            cout << m(i, j) << "\t";
        }
        cout << endl;
    }

return 0;

}

