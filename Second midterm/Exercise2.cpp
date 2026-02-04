#include <iostream>
#include <cstring>

using namespace std;


class Vozac{
protected:
    char ime[100];
    int vozrast;
    int brojNaTrki;
    bool veteran;
public:
    Vozac(){

    }
    friend ostream &operator<<(ostream &os, Vozac &other){
        os<<other.ime<<endl<<other.vozrast<<endl<<other.brojNaTrki<<endl;
        if(other.veteran)os<<"VETERAN"<<endl;
        return os;
    }

    virtual float zarabotuvachka()=0;
    virtual float danok()=0;
};

class Avtomobilist:public Vozac{
protected:
    float cenaAvtomobil;
public:
    Avtomobilist(char * ime,int vozrast,int trki,bool vet,float cena_avto){
        strcpy(this->ime,ime);
        this->vozrast=vozrast;
        brojNaTrki=trki;
        veteran=vet;
        cenaAvtomobil=cena_avto;
    }

    bool &operator ==(const Vozac &other){
    };

    float zarabotuvachka() override{
        return cenaAvtomobil/5;
    }

    float danok() override{
        if(brojNaTrki>10){
            return 0.15*zarabotuvachka();
        }else return 0.10*zarabotuvachka();
    }

};

class Motociklist:public Vozac{
protected:
    int mokjnost;
public:
    Motociklist(char * ime,int vozrast,int trki,bool vet,int mokj){
        strcpy(this->ime,ime);
        this->vozrast=vozrast;
        brojNaTrki=trki;
        veteran=vet;
        mokjnost=mokj;
    }

    float zarabotuvachka() override{
        return mokjnost*20;
    }

    float danok() override{
        if(veteran){
            return 0.25*zarabotuvachka();
        }else return 0.20*zarabotuvachka();
    }

};

int soIstaZarabotuvachka(Vozac ** v,int n, Vozac * vx){
    int broj=0;
    for(int i=0;i<n;i++){
        if(v[i]->zarabotuvachka()==vx->zarabotuvachka()){
            broj++;
        }
    }
    return broj;
}

// vashiot kod ovde

int main() {
    int n, x;
    cin >> n >> x;
    Vozac **v = new Vozac*[n];
    char ime[100];
    int vozrast;
    int trki;
    bool vet;
    for(int i = 0; i < n; ++i) {
        cin >> ime >> vozrast >> trki >> vet;
        if(i < x) {
            float cena_avto;
            cin >> cena_avto;
            v[i] = new Avtomobilist(ime, vozrast, trki, vet, cena_avto);
        } else {
            int mokjnost;
            cin >> mokjnost;
            v[i] = new Motociklist(ime, vozrast, trki, vet, mokjnost);
        }
    }
    cout << "=== DANOK ===" << endl;
    for(int i = 0; i < n; ++i) {
        cout << *v[i];
        cout << v[i]->danok() << endl;
    }
    cin >> ime >> vozrast >> trki >> vet;
    int mokjnost;
    cin >> mokjnost;
    Vozac *vx = new Motociklist(ime, vozrast, trki, vet, mokjnost);
    cout << "=== VOZAC X ===" << endl;
    cout << *vx;
    cout << "=== SO ISTA ZARABOTUVACKA KAKO VOZAC X ===" << endl;
    cout << soIstaZarabotuvachka(v, n, vx);
    for(int i = 0; i < n; ++i) {
        delete v[i];
    }
    delete [] v;
    delete vx;
    return 0;
}