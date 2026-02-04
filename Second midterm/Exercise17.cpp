#include <iostream>
#include <cstring>
using namespace std;

// vashiot kod ovde
class FudbalskaEkipa{
protected:
    char trainerName[100];
    int golovi[10];
    int totalGoals;
public:
    FudbalskaEkipa(char* trainer, int * gol){
        strcpy(trainerName,trainer);
        for(int i=0;i<10;i++){
            golovi[i]=0;
        }
        for(int i=0;i<10;i++){
            if(gol[i]){
                golovi[i]=gol[i];
            }
        }
        totalGoals=0;
    }

    virtual int uspeh()const=0;

    virtual void print(ostream &os)const{
        os<<trainerName<<endl;
        os<<uspeh()<<endl;
    }

    friend ostream &operator<<(ostream &os, const FudbalskaEkipa &other){
        other.print(os);
        return os;
    }

    FudbalskaEkipa &operator +=(int x){
        golovi[totalGoals]=x;
        totalGoals++;

        return *this;
    }

    const char *getTrainerName() const {
        return trainerName;
    }

    const int *getGolovi() const {
        return golovi;
    }

    bool operator >(FudbalskaEkipa &other)const {
        return uspeh()>other.uspeh();
    }
};

class Klub:public FudbalskaEkipa{
private:
    char ime[100];
    int tituli;
public:
    Klub(char *trainer, int *gol, char*x, int t) : FudbalskaEkipa(trainer, gol) {
        strcpy(ime,x);
        tituli=t;
    }

    void print(ostream &os)const override{
        os<<ime<<endl;
        os<<trainerName<<endl;
        os<<this->uspeh()<<endl;
    }

    friend ostream &operator<<(ostream &os, Klub &other){
       other.print(os);

        return os;
    }

    int uspeh()const override{
        int sum=0;
        for(int i=0;i<10;i++){
            sum+=golovi[i];
        }
        sum=sum*3+tituli*1000;
        return sum;
    }


};
class Reprezentacija:public FudbalskaEkipa{
private:
    char country[100];
    int international;
public:
    Reprezentacija(char *trainer, int *gol, char*x, int t) : FudbalskaEkipa(trainer, gol) {
        strcpy(country,x);
        international=t;
    }

    void print(ostream &os)const override{
        os<<country<<endl;
        os<<trainerName<<endl;
        os<<uspeh()<<endl;
    }

    friend ostream &operator<<(ostream &os, Reprezentacija &other){
        other.print(os);

        return os;
    }

    int uspeh()const override{
        int sum=0;
        for(int i=0;i<10;i++){
            sum+=golovi[i];
        }
        sum=sum*3+international*50;
        return sum;
    }

    const char *getCountry() const {
        return country;
    }

    int getInternational() const {
        return international;
    }
};


void najdobarTrener(FudbalskaEkipa ** ekipi, int n){
    int najgolemUspeh=ekipi[0]->uspeh();
    int index=0;
    for(int i=0;i<n;i++){
        if(ekipi[i]->uspeh()>najgolemUspeh){
            najgolemUspeh=ekipi[i]->uspeh();
            index=i;
        }
    }
    if(Reprezentacija *r = dynamic_cast<Reprezentacija*>(ekipi[index])){
        cout<<*r<<endl;
    }else if(Klub *k = dynamic_cast<Klub*>(ekipi[index])){
        cout<<*k<<endl;
    }else{
        cout<<*ekipi[index];
    }

}

int main() {
    int n;
    cin >> n;
    FudbalskaEkipa **ekipi = new FudbalskaEkipa*[n];
    char coach[100];
    int goals[10];
    char x[100];
    int tg;
    for (int i = 0; i < n; ++i) {
        int type;
        cin >> type;
        cin.getline(coach, 100);
        cin.getline(coach, 100);
        for (int j = 0; j < 10; ++j) {
            cin >> goals[j];
        }
        cin.getline(x, 100);
        cin.getline(x, 100);
        cin >> tg;
        if (type == 0) {
            ekipi[i] = new Klub(coach, goals, x, tg);
        } else if (type == 1) {
            ekipi[i] = new Reprezentacija(coach, goals, x, tg);
        }
    }
    cout << "===== SITE EKIPI =====" << endl;
    for (int i = 0; i < n; ++i) {
        cout << *ekipi[i];
    }
    cout << "===== DODADI GOLOVI =====" << endl;
    for (int i = 0; i < n; ++i) {
        int p;
        cin >> p;
        cout << "dodavam golovi: " << p << endl;
        *ekipi[i] += p;
    }
    cout << "===== SITE EKIPI =====" << endl;
    for (int i = 0; i < n; ++i) {
        cout << *ekipi[i];
    }
    cout << "===== NAJDOBAR TRENER =====" << endl;
    najdobarTrener(ekipi, n);
    for (int i = 0; i < n; ++i) {
        delete ekipi[i];
    }
    delete [] ekipi;
    return 0;
}