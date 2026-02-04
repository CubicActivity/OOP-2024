#include <iostream>
#include <cstring>

using namespace std;

enum Tip{LINUX,UNIX,WINDOWS};

class OperativenSistem{
private:
    string Sys[3];

    char * operatingSystemName;
    float version;
    Tip os;
    float size; //in gigabytes

    void copy_system(const OperativenSistem &other){
        operatingSystemName=new char[strlen(other.operatingSystemName)+1];
        strcpy(operatingSystemName,other.operatingSystemName);
        version=other.version;
        os=other.os;
        size=other.size;
        Sys[0]= "LINUX";
        Sys[1]="UNIX";
        Sys[2]="WINDOWS";
    }

public:
    OperativenSistem(){
        operatingSystemName=new char[20];
        strcpy(operatingSystemName,"SYSNAME");
        os=LINUX;
        version=0;
        size=0;
        Sys[0]= "LINUX";
        Sys[1]="UNIX";
        Sys[2]="WINDOWS";

    }
    OperativenSistem(char * SystemName, const float vers, Tip op, const float siz){
        operatingSystemName=new char[strlen(SystemName)+1];
        strcpy(operatingSystemName,SystemName);
        version=vers;
        os=op;
        size=siz;
        Sys[0]= "LINUX";
        Sys[1]="UNIX";
        Sys[2]="WINDOWS";
    }

    OperativenSistem(const OperativenSistem &other){
        copy_system(other);
    }

    ~OperativenSistem(){
        delete [] operatingSystemName;
    }

    OperativenSistem &operator=(const OperativenSistem &other){
        if(this!=&other){
            delete[] operatingSystemName;
            copy_system(other);
        }return *this;
    }

    void pecati(){
        cout<<"Ime: "<<operatingSystemName<<" Verzija: "<<version<<" Tip: "<<os<<" Golemina:"<<size<<"GB"<<endl;
    }

    bool ednakviSe(const OperativenSistem &other){
        return strcmp(this->operatingSystemName,other.operatingSystemName)==0 && (version==other.version) && (os==other.os) && (size==other.size);
    }

    int sporediVerzija(const OperativenSistem &other){
        if(version==other.version) return 0;
        else if(version<other.version)return -1;
        else return 1;
    }

    bool istaFamilija(const OperativenSistem &sporedba){
        return strcmp(operatingSystemName,sporedba.operatingSystemName)==0 && os==sporedba.os;
    }

    const string *getSys() const {
        return Sys;
    }

    char *getOperatingSystemName() const {
        return operatingSystemName;
    }

    float getVersion() const {
        return version;
    }

    Tip getOs() const {
        return os;
    }

    float getSize() const {
        return size;
    }

};

class Repozitorium{
private:
    char ime [20];
    OperativenSistem * sistemi;
    int brojNaSistemi;

public:
    Repozitorium(const char*ime){
        strcpy(this->ime,ime);
        sistemi= new OperativenSistem[0];
        brojNaSistemi=0;
    }
    ~Repozitorium(){
        delete [] sistemi;
    }

    void pecatiOperativniSistemi(){
        cout<<"Repozitorium: "<<ime<<endl;
        for(int i=0;i<brojNaSistemi;i++){
            sistemi[i].pecati();
        }
    }

    void izbrishi(const OperativenSistem &operativenSis){
        int idx=-1;
        for(int i=0;i<brojNaSistemi;i++){
            if(sistemi[i].ednakviSe(operativenSis)){
                idx=i;
                break;
            }
        }

        if(idx==-1){
            return;
        }
        for(int i=idx;i<brojNaSistemi-1;i++){
            sistemi[i]=sistemi[i+1];
        }
        brojNaSistemi--;
    }

    void dodadi(const OperativenSistem &operativenSistem){
        for(int i = 0; i < brojNaSistemi; i++) {
            if(sistemi[i].istaFamilija(operativenSistem) && sistemi[i].sporediVerzija(operativenSistem) == -1) {
                sistemi[i] = operativenSistem;
                return;
            }
        }

        OperativenSistem* tmp = new OperativenSistem[brojNaSistemi + 1];
        for(int i = 0; i < brojNaSistemi; i++) {
            tmp[i] = sistemi[i];
        }
        tmp[brojNaSistemi++] = operativenSistem;

        delete [] sistemi;
        this->sistemi = new OperativenSistem[brojNaSistemi];
        for(int i = 0; i < brojNaSistemi; i++) {
            this->sistemi[i] = tmp[i];
        }
        delete [] tmp;

    }

    const char *getIme() const {
        return ime;
    }

    OperativenSistem *getSistemi() const {
        return sistemi;
    }

    int getBrojNaSistemi() const {
        return brojNaSistemi;
    }

};


int main() {
    char repoName[20];
    cin>>repoName;
    Repozitorium repozitorium=Repozitorium(repoName);
    int brojOperativniSistemi = 0;
    cin>>brojOperativniSistemi;
    char ime[20];
    float verzija;
    int tip;
    float golemina;
    for (int i = 0; i<brojOperativniSistemi; i++){
        cin>>ime;
        cin>>verzija;
        cin>>tip;
        cin>>golemina;
        OperativenSistem os = OperativenSistem(ime, verzija, (Tip)tip, golemina);
        repozitorium.dodadi(os);
        }

    repozitorium.pecatiOperativniSistemi();
    cin>>ime;
    cin>>verzija;
    cin>>tip;
    cin>>golemina;
    OperativenSistem os = OperativenSistem(ime, verzija, (Tip)tip, golemina);
    cout<<"=====Brishenje na operativen sistem====="<<endl;
    repozitorium.izbrishi(os);
    repozitorium.pecatiOperativniSistemi();
    return 0;
}