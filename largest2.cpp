// Find Largest of Two number
#include <iostream>
using namespace std;

int main(){
    int a, b;

    cout<<"Enter two number:";
    cin>> a >> b;

    if(a>b){
        cout<<"Largest ="<<a;
    }else{
        cout<<"Largest ="<<b;
    }
    return 0;

}