// Display Elements of an array
#include <iostream>
using namespace std;

int main(){
    int numbers[5]= {1, 2, 3, 4, 5};

    cout<<"Array Elements: ";

    for(int i=0; i<5; i++){
        cout<< numbers[i]<<" ";
    }
    return 0;
}