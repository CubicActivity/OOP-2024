#include<iostream>
#include<cstring>
using namespace std;

//место за вашиот код
class Delo{
private:
    char name[50];
    int year;
    char country[50];
public:
    Delo(){

    }
    Delo(const char * ime,const int godina,const char * zemja){
        strcpy(name,ime);
        year=godina;
        strcpy(country,zemja);
    }

    Delo(const Delo &other){
        strcpy(name, other.name);
        year = other.year;
        strcpy(country, other.country);
    }

    bool operator==(const Delo &other){
        return (strcmp(name,other.name)==0);
    }

    Delo const &operator=(const Delo &other){
        if(this!=&other) {
            strcpy(name, other.name);
            year = other.year;
            strcpy(country, other.country);
        }
        return *this;
    }

    const char *getIme() const {
        return name;
    }

    int getYear() const {
        return year;
    }

    const char *getCountry() const {
        return country;
    }

};

class Pretstava{
protected:
    Delo delo;
    int brojProdadeniKarti;
    char data[15];
public:

    Pretstava(const Delo &d,const int brojProdadeni,const char * data){
        delo=d;
        brojProdadeniKarti=brojProdadeni;
        strcpy(this->data,data);
    }

    const Delo &getDelo() const {
        return delo;
    }

    int getBrojProdadeniKarti() const {
        return brojProdadeniKarti;
    }

    const char *getData() const {
        return data;
    }

    virtual int cena()const{
        int m=0,n=0;
        if(delo.getYear()>=1900)m=50;
        else if(delo.getYear()>=1800)m=75;
        else m=100;

        if(strcmp(delo.getCountry(),"Italija")==0)n=100;
        else if(strcmp(delo.getCountry(),"Rusija")==0)n=150;
        else n=80;
        return m+n;
    }

};

class Balet:public Pretstava{

public:
    static int cenaBalet;
    Balet(const Delo d,const  int brojProdadeni,const  char *data) : Pretstava(d, brojProdadeni, data) {

    }

    int cena()const override{
        int m=0,n=0;
        if(delo.getYear()>=1900)m=50;
        else if(delo.getYear()>=1800)m=75;
        else m=100;

        if(strcmp(delo.getCountry(),"Italija")==0)n=100;
        else if(strcmp(delo.getCountry(),"Rusija")==0)n=150;
        else n=80;
        return m+n+cenaBalet;
    }

    static void setCenaBalet(int x){
        cenaBalet=x;
    }
};
int Balet::cenaBalet=150;

class Opera:public Pretstava{

public:
    Opera(const Delo &d,const  int brojProdadeni,const  char *data) : Pretstava(d, brojProdadeni, data) {

    }
    int cena() const override{
        int m=0,n=0;
        if(delo.getYear()>=1900)m=50;
        else if(delo.getYear()>=1800)m=75;
        else m=100;

        if(strcmp(delo.getCountry(),"Italija")==0)n=100;
        else if(strcmp(delo.getCountry(),"Rusija")==0)n=150;
        else n=80;
        return m+n;
    }


};

//citanje na delo
Delo readDelo(){
    char ime[50];
    int godina;
    char zemja[50];
    cin>>ime>>godina>>zemja;
    return Delo(ime,godina,zemja);
}
//citanje na pretstava
Pretstava* readPretstava(){
    int tip; //0 za Balet , 1 za Opera
    cin>>tip;
    Delo d=readDelo();
    int brojProdadeni;
    char data[15];
    cin>>brojProdadeni>>data;

    if (tip==0)  return new Balet(d,brojProdadeni,data);
    else return new Opera(d,brojProdadeni,data);
}

int prihod(Pretstava **pole,int n){
    int money=0;
    for(int i=0;i<n;i++){
        money+=(pole[i]->cena())* (pole[i]->getBrojProdadeniKarti());
    }
    return money;
}

int brojPretstaviNaDelo(Pretstava **pole,int n,Delo &f){
    int count=0;
    for(int i=0;i<n;i++){
        if(strcmp(pole[i]->getDelo().getIme(),f.getIme())==0){
            count++;
        }
    }
    return count;
}

int main(){
    int test_case;
    cin>>test_case;

    switch(test_case){
        case 1:
            //Testiranje na klasite Opera i Balet
        {
            cout<<"======TEST CASE 1======="<<endl;
            Pretstava* p1=readPretstava();
            cout<<p1->getDelo().getIme()<<endl;
            Pretstava* p2=readPretstava();
            cout<<p2->getDelo().getIme()<<endl;
        }break;

        case 2:
            //Testiranje na  klasite Opera i Balet so cena
        {
            cout<<"======TEST CASE 2======="<<endl;
            Pretstava* p1=readPretstava();
            cout<<p1->cena()<<endl;
            Pretstava* p2=readPretstava();
            cout<<p2->cena()<<endl;
        }break;

        case 3:
            //Testiranje na operator ==
        {
            cout<<"======TEST CASE 3======="<<endl;
            Delo f1=readDelo();
            Delo f2=readDelo();
            Delo f3=readDelo();

            if (f1==f2) cout<<"Isti se"<<endl; else cout<<"Ne se isti"<<endl;
            if (f1==f3) cout<<"Isti se"<<endl; else cout<<"Ne se isti"<<endl;

        }break;

        case 4:
            //testiranje na funkcijata prihod
        {
            cout<<"======TEST CASE 4======="<<endl;
            int n;
            cin>>n;
            Pretstava **pole=new Pretstava*[n];
            for (int i=0;i<n;i++){

                pole[i]=readPretstava();

            }
            cout<<prihod(pole,n);
        }break;

        case 5:
            //testiranje na prihod so izmena na cena za 3d proekcii
        {
            cout<<"======TEST CASE 5======="<<endl;
            int cenaBalet;
            cin>>cenaBalet;
            Balet::setCenaBalet(cenaBalet);
            int n;
            cin>>n;
            Pretstava **pole=new Pretstava*[n];
            for (int i=0;i<n;i++){
                pole[i]=readPretstava();
            }
            cout<<prihod(pole,n);
        }break;

        case 6:
            //testiranje na brojPretstaviNaDelo
        {
            cout<<"======TEST CASE 6======="<<endl;
            int n;
            cin>>n;
            Pretstava **pole=new Pretstava*[n];
            for (int i=0;i<n;i++){
                pole[i]=readPretstava();
            }

            Delo f=readDelo();
            cout<<brojPretstaviNaDelo(pole,n,f);
        }break;

    };


    return 0;
}
