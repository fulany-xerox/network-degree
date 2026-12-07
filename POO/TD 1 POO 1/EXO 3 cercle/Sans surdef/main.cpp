#include "cercle.h"

int main()
{cercle c1(1,2,5),c2(2,2,4) , c3(0,2,7);
    centre C={0,2};

    cout<<"===================================="<<endl;
    afficher_centre(C);

    c1.afficher_cercle();

    int p=c2.perimetre();
    cout<<"Le périmètre de c2 est "<<p<<endl;

    float s=c3.surface() ;
    cout<<"La surface de c3 est "<<s<<endl;

    if(c1.compare(c3))
        cout<<"c1 est égal c3"<<endl;
    else
        cout<<"c1 est différent de c3"<<endl;

    cout<<"===================================="<<endl;
    return 0;
}
