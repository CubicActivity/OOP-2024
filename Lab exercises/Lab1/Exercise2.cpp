#include <iostream>

using namespace std;

struct Engine{
    int horsepower, torque;
};

struct Car{
    char proizvoditel[100];
    int godinaNaProizvodstvo;
    Engine engine;
    
    void print(){
        cout<<"Manufacturer: "<<proizvoditel<<endl;
        cout<<"Horsepower: "<<engine.horsepower<<endl;
        cout<<"Torque: "<<engine.torque<<endl;
    }
    void input(){
        cin>>proizvoditel>>godinaNaProizvodstvo>>engine.horsepower>>engine.torque;
    }
};

void printCars(Car *koli,int n){
    int indexSmallest=0, indexSmallest2=0;
    for(int i=0;i<n;i++){
        if(koli[i].engine.horsepower<koli[indexSmallest].engine.horsepower){
            if(koli[indexSmallest].engine.horsepower<koli[indexSmallest2].engine.horsepower){
                indexSmallest2=indexSmallest;
            }
            indexSmallest=i;
            
        }else if(koli[i].engine.horsepower<koli[indexSmallest2].engine.horsepower){
            indexSmallest2=i;
        }
    }
    
    if(koli[indexSmallest].engine.torque>koli[indexSmallest2].engine.torque){
        koli[indexSmallest].print();
    }else koli[indexSmallest2].print();
}

int main()
{
    
    int n;
    cin>>n;
    Car koli[n];
    for(int i=0;i<n;i++){
        koli[i].input();
    }
    printCars(koli,n);
    
    return 0;
}
