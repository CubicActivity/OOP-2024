#include<iostream>
#include <cstring>
#include <string>
using namespace std;

struct Voz{
    char relacija[50];
    double kilometri;
    int patnici;
};

struct ZeleznickaStanica{
    char grad [20];
    Voz vozovi[30];
    int brojNaVozovi;
};

void najkratkaRelacija(ZeleznickaStanica* zs, int n, char* grad) {
    float najkratka;
    char relacija[50];
    int flag = 0;

    for(int i = 0; i < n; i++) {
        if(strcmp(zs[i].grad, grad) != 0) {
            continue;
        }

        for(int j = 0; j < zs[i].brojNaVozovi; j++) {
            if(!flag) {
                strcpy(relacija, zs[i].vozovi[j].relacija);
                najkratka = zs[i].vozovi[j].kilometri;
                flag = 1;
            }

            if(zs[i].vozovi[j].kilometri > najkratka) {
                continue;
            }

            najkratka = zs[i].vozovi[j].kilometri;
            strcpy(relacija, zs[i].vozovi[j].relacija);
        }
    }

    cout << "Najkratka relacija: " << relacija << " (" << najkratka << " km)\n";
}
int main(){

    int n;
    cin>>n; //se cita brojot na zelezlnichki stanici

    ZeleznickaStanica zStanica[100];
    for (int i=0;i<n;i++){
        //se citaat infomracii za n zelezlnichkite stanici i se zacuvuvaat vo poleto zStanica

        cin>>zStanica[i].grad;
        cin>>zStanica[i].brojNaVozovi;
        for(int j=0;j<zStanica[i].brojNaVozovi;j++){
            cin>>zStanica[i].vozovi[j].relacija;
            cin>>zStanica[i].vozovi[j].kilometri;
            cin>>zStanica[i].vozovi[j].patnici;
        }

    }

    char grad[25];
    cin>>grad;

    najkratkaRelacija(zStanica,n,grad);
    return 0;
}
