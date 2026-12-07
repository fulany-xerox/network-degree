#include "compsurdef.h"
using namespace std;
int main(){

    complexe c, c1(1,3), c2(3,4),c3;
    cout<<"La partie reelle de c1 est " <<c1.reelle()<< endl;
    cout<<"Sa partie imaginaire est "<<c1.imaginaire()<< endl;

    cout<<"Le module de C2 est "<<c2.module()<<endl ;

    cout<<"c1+c2=";
    c=c1+c2;
    cout<<c;

    cout<<endl;
    cout<<"c1*c2=";
    c3=c1*c2;
    cout<<c3;



    return 0;
}
