#include<iostream>
#include<cstring>
using namespace std;

class Patnik{

private:
char ime[100];
int klasa;
bool imaVelosiped;
public:

    Patnik(){
        strcpy(this->ime,"");
        klasa=0;
        imaVelosiped=false;
    }
    Patnik(char * ime,int classs, bool velo){
        strcpy(this->ime,ime);
        klasa=classs;
        imaVelosiped=velo;
    }

    Patnik(const Patnik & patnik){
        strcpy(ime, patnik.getIme());
        klasa=patnik.getKlasa();
        imaVelosiped=patnik.isImaVelosiped();
    }

    friend ostream &operator<<(ostream &os, const Patnik &other){
        return os<<other.ime<<" "<<other.klasa<<" "<<other.imaVelosiped<<endl;;
    }

    const char *getIme() const {
        return ime;
    }

    int getKlasa() const {
        return klasa;
    }

    bool isImaVelosiped() const {
        return imaVelosiped;
    }

};

class Voz{
private:
    char destinacija[100];
    Patnik * patnici;
    int brojNaPatnici;
    int maxVelosipedi;

    void copy_voz(const Voz &other){
        strcpy(destinacija,other.getDestinacija());
        patnici=new Patnik[other.getBrojNaPatnici()+1];
        for(int i=0;i<other.getBrojNaPatnici();i++){
            patnici[i]=other.patnici[i];
        }
        this->maxVelosipedi=other.getMaxVelosipedi();
        this->brojNaPatnici=other.getBrojNaPatnici();

    }

public:
    Voz(const char * destinacija="", const int velosipedi=0){
        strcpy(this->destinacija,destinacija);
        this->maxVelosipedi=velosipedi;
        brojNaPatnici=0;
        patnici=new Patnik[0];
    }

    Voz(const Voz &other){
        copy_voz(other);
    }

    ~Voz(){
        delete[] patnici;
    };

    const Voz &operator +=(const Patnik &other) {
        int velosipediLeft = maxVelosipedi;

        if (other.isImaVelosiped() && maxVelosipedi>0) {
                Patnik *temp = new Patnik[brojNaPatnici + 1];
                for (int i = 0; i < brojNaPatnici; i++) {
                    temp[i] = patnici[i];
                }
                temp[brojNaPatnici] = other;
                delete[] patnici;
                brojNaPatnici++;
                patnici = new Patnik[brojNaPatnici + 1];
                for (int i = 0; i < brojNaPatnici; i++) {
                    patnici[i] = temp[i];
                }
                delete[] temp;
                return *this;

            
        }else if(!other.isImaVelosiped()){
            Patnik *temp = new Patnik[brojNaPatnici + 1];
            for (int i = 0; i < brojNaPatnici; i++) {
                temp[i] = patnici[i];
            }
            temp[brojNaPatnici] = other;
            delete[] patnici;
            brojNaPatnici++;
            patnici = new Patnik[brojNaPatnici + 1];
            for (int i = 0; i < brojNaPatnici; i++) {
                patnici[i] = temp[i];
            }
            delete[] temp;

        }
        return *this;
    }
    friend ostream &operator<<(ostream &os, const Voz &voz){
        os<<voz.getDestinacija()<<endl;
        for(int i=0;i<voz.getBrojNaPatnici();i++){
            os<<voz.patnici[i].getIme()<<endl<<voz.patnici[i].getKlasa()<<endl<<voz.patnici[i].isImaVelosiped()<<endl<<endl;
        }
        return os;
    }

    void patniciNemaMesto(){
        int nemaMestoprva= 0;
        int nemaMestoVtora=0;
        int bikesLeft=maxVelosipedi;
        //vkupen broj na patnici od 1va i 2ra klasa koi nemaat mesto da vlezat so velo
        for(int i=0;i<brojNaPatnici;i++){
            if(patnici[i].getKlasa()==1 && patnici[i].isImaVelosiped()){
                if(bikesLeft>0){
                    bikesLeft--;
                }else {
                    nemaMestoprva++;
                }
            }
        }
        for(int i=0;i<brojNaPatnici;i++){
            if(patnici[i].getKlasa()==2 && patnici[i].isImaVelosiped()){
                if(bikesLeft>0){
                    bikesLeft--;
                }else {
                    nemaMestoVtora++;
                }
            }
        }
        cout<<"Brojot na patnici od 1-va klasa koi ostanale bez mesto e: "<<nemaMestoprva<<endl;
        cout<<"Brojot na patnici od 2-ra klasa koi ostanale bez mesto e: "<<nemaMestoVtora<<endl;

    }

    const char *getDestinacija() const {
        return destinacija;
    }

    Patnik *getPatnici() const {
        return patnici;
    }

    int getBrojNaPatnici() const {
        return brojNaPatnici;
    }

    int getMaxVelosipedi() const {
        return maxVelosipedi;
    }

};


int main()
{
    Patnik p;
    char ime[100], destinacija[100];
    int n;
    bool velosiped;
    int klasa;
    int maxv;
    cin >> destinacija >> maxv;
    cin >> n;
    Voz v(destinacija, maxv);

    //cout<<v<<endl;
    for (int i = 0; i < n; i++){
        cin >> ime >> klasa >> velosiped;
        Patnik p(ime, klasa, velosiped);
        //cout<<p<<endl;
        v += p;
    }
    cout << v;
    v.patniciNemaMesto();

    return 0;
}
