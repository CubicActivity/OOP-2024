#include <iostream>
#include <cstring>

using namespace std;

class Ucesnik{
private:
    char * ime;
    bool pol;
    int vozrast;

    void copy_ucesnik(const Ucesnik &other){
        ime=new char[strlen(other.getIme())+1];
        strcpy(ime,other.getIme());
        pol=other.isPol();
        vozrast=other.getVozrast();
    }

public:

    Ucesnik(){
        ime= new char[5];
        strcpy(this->ime,"ime");
        vozrast=0;
        pol=false;
    }
       Ucesnik(char * name, bool gender, int age){
        ime=new char[strlen(name)+1];
        strcpy(ime,name);
        pol=gender;
        vozrast=age;
    }

    Ucesnik(const Ucesnik &other){
        copy_ucesnik(other);
    }

    ~Ucesnik(){
        delete[] ime;
    }

    Ucesnik &operator =(const Ucesnik &other){
        if(this!=&other){

            delete[] ime;
            copy_ucesnik(other);
        }
        return *this;
    }

    bool operator >(const Ucesnik &other)const{
        return (other.vozrast>vozrast);

    }

    friend ostream &operator<<(ostream &os, const Ucesnik &other){
        os<<other.ime<<"\n"<<(other.pol?"mashki":"zhenski")<<"\n"<<other.vozrast;
        return os;
    }

    char *getIme() const {
        return ime;
    }

    bool isPol() const {
        return pol;
    }

    int getVozrast() const {
        return vozrast;
    }
};

class Maraton{
private:
    char lokacija[100];
    Ucesnik *ucesnici;
    int brojNaUcesnici;

    void copy_maraton(const Maraton &other){
        strcpy(lokacija,other.lokacija);
        brojNaUcesnici=other.brojNaUcesnici;
        ucesnici=new Ucesnik[brojNaUcesnici+1];
        for(int i=0;i<brojNaUcesnici;i++){
            ucesnici[i]=other.ucesnici[i];
        }
    }

public:
    Maraton(){
    strcpy(lokacija,"ucesnik");
    ucesnici=nullptr;
    brojNaUcesnici=0;
    }
    Maraton(char *lokacija){
        strcpy(this->lokacija,lokacija);
        ucesnici = nullptr;
        brojNaUcesnici = 0;
    }

    Maraton(const Maraton & other){
        copy_maraton(other);
    }

    ~Maraton(){
        delete[] ucesnici;
    }

    Maraton &operator =(const Maraton &other){
        if(this!=&other){
            brojNaUcesnici=other.brojNaUcesnici;
            strcpy(lokacija,other.lokacija);
            delete[] ucesnici;
            ucesnici=new Ucesnik[brojNaUcesnici+1];
            for(int i=0;i<brojNaUcesnici;i++){
                ucesnici[i]=other.ucesnici[i];
            }
        }
        return *this;
    }

    Maraton &operator +=(const Ucesnik &other){
        Ucesnik *temp= new Ucesnik[brojNaUcesnici+1];
        for(int i=0;i<brojNaUcesnici;i++){
            temp[i]=ucesnici[i];
        }
        temp[brojNaUcesnici]=other;
        delete [] ucesnici;
        brojNaUcesnici++;
        ucesnici= new Ucesnik[brojNaUcesnici];
        for(int i=0;i<brojNaUcesnici;i++){
            ucesnici[i]=temp[i];
        }
        delete[] temp;
        return *this;
    }


    float prosecnoVozrast(){
        int avg=0;
        for(int i=0;i<brojNaUcesnici;i++){
            avg+=ucesnici[i].getVozrast();
        }
        return (float)avg/(float)brojNaUcesnici;
    }

    void pecatiPomladi(Ucesnik &u){
        for(int i=0;i<brojNaUcesnici;i++){
            if(ucesnici[i].getVozrast()<u.getVozrast()){
                cout<<ucesnici[i]<<endl;
            }
        }
    }

};

// vashiot kod ovde

int main() {
    char ime[100];
    bool maski;
    int vozrast, n;
    cin >> n;
    char lokacija[100];
    cin >> lokacija;
    Maraton m(lokacija);
    Ucesnik **u = new Ucesnik*[n];
    for(int i = 0; i < n; ++i) {

        cin >> ime >> maski >> vozrast;
        u[i] = new Ucesnik(ime, maski, vozrast);
        m += *u[i];

    }
    m.pecatiPomladi(*u[n - 1]);
    cout << m.prosecnoVozrast() << endl;
    for(int i = 0; i < n; ++i) {
        delete u[i];
    }
    delete [] u;
    return 0;
}