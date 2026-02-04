#include<iostream>
#include<cstring>
using namespace std;

// vasiot kod za klasite ovde

class StockRecord{
private:
    char ID[12];
    char Name[50];
    double priceBought;
    double currentPrice;
    int totalShares;

    void copy_stockrecord(const StockRecord &other){
        strcpy(this->ID,other.getId());
        strcpy(this->Name,other.getName());
        priceBought=other.getPriceBought();
        currentPrice=other.currentPrice;
        totalShares=other.totalShares;

    }

public:

    StockRecord(const char * id="",const char* name="",const double bought=0,const int total=0,const double current=0){
        strcpy(ID,id);
        strcpy(Name,name);
        priceBought=bought;
        currentPrice=current;
        totalShares=total;
    }
    StockRecord(const StockRecord & other){
        copy_stockrecord(other);
    }
    ~StockRecord(){

    }

     StockRecord &operator=(const StockRecord &other){
        if(this!=&other) {
            copy_stockrecord(other);
        }
        return *this;
    }

    friend ostream &operator <<(ostream &os, const StockRecord &other){
        return os<<other.getName()<<" "<<other.getTotalShares()<<" "<<other.getPriceBought()<<" "<<other.getCurrentPrice()<<" "<<other.profit()<<endl;
    }

    void setNewPrice(double c){
        currentPrice=c;
    }

    double value() const{
        return currentPrice*totalShares;
    }
     double profit()const{
        return totalShares*(currentPrice-priceBought);
    }


    const char *getId() const {
        return ID;
    }

    const char *getName() const {
        return Name;
    }

    double getPriceBought() const {
        return priceBought;
    }

    double getCurrentPrice() const {
        return currentPrice;
    }

    int getTotalShares() const {
        return totalShares;
    }

};


class Client{
private:
    char ime[60];
    int ID;
    StockRecord *poseduvaniKompanii;
    int brojNaPoseduvaniKompanii;

    void copy_client(const Client& other){
        strcpy(this->ime, other.ime);
        this->ID = other.ID;
        this->poseduvaniKompanii = new StockRecord[other.brojNaPoseduvaniKompanii];
        for(int i = 0; i < other.brojNaPoseduvaniKompanii; i++) {
            this->poseduvaniKompanii[i] = other.poseduvaniKompanii[i];
        }
        this->brojNaPoseduvaniKompanii = other.brojNaPoseduvaniKompanii;
    }
public:

    Client() {
        strcpy(this->ime, "client");
        this->poseduvaniKompanii = nullptr;
        this->ID = this->brojNaPoseduvaniKompanii = 0;
    }

    Client(const char * name,const int id){
        strcpy(this->ime,name);
        ID=id;
        this->poseduvaniKompanii = new StockRecord[0];
        this->brojNaPoseduvaniKompanii = 0;

    }
    Client(const Client &client){
        copy_client(client);
    }
    ~Client(){
        delete [] poseduvaniKompanii;
    }

     double totalValue() const{
        double vkupno=0;
        for(int i=0;i<brojNaPoseduvaniKompanii;i++){
            vkupno+=poseduvaniKompanii[i].value();
        }

        return vkupno;
    }

    Client &operator=(const Client& other){
        if(this==&other){
            return *this;
        }
            delete [] poseduvaniKompanii;
            copy_client(other);
            return *this;

    }

    Client &operator+=(const StockRecord &newKompanija){
        StockRecord* tmp = new StockRecord[brojNaPoseduvaniKompanii + 1];
        for(int i = 0; i < brojNaPoseduvaniKompanii; i++) {
            tmp[i] = this->poseduvaniKompanii[i];
        }
        tmp[brojNaPoseduvaniKompanii++] = newKompanija;

        delete [] poseduvaniKompanii;
        this->poseduvaniKompanii = new StockRecord[brojNaPoseduvaniKompanii];
        for(int i = 0; i < brojNaPoseduvaniKompanii; i++) {
            this->poseduvaniKompanii[i] = tmp[i];
        }
        delete [] tmp;

        return *this;
    }



    friend ostream &operator <<(ostream &os, const Client &other){
        cout<<other.ID<<" "<<other.totalValue()<<endl;
        for(int i=0;i<other.brojNaPoseduvaniKompanii;i++){
            cout<<other.poseduvaniKompanii[i];
        }
        return os;
    }

};



// ne menuvaj vo main-ot

int main(){

    int test;
    cin >> test;

    if(test == 1){
        double price;
        cout << "=====TEST NA KLASATA StockRecord=====" << endl;
        StockRecord sr("1", "Microsoft", 60.0, 100);
        cout << "Konstruktor OK" << endl;
        cin >> price;
        sr.setNewPrice(price);
        cout << "SET metoda OK" << endl;
    }
    else if(test == 2){
        cout << "=====TEST NA METODITE I OPERATOR << OD KLASATA StockRecord=====" << endl;
        char id[12], company[50];
        double price, newPrice;
        int n, shares;
        cin >> n;
        for(int i = 0; i < n; ++i){
            cin >> id;
            cin >> company;
            cin >> price;
            cin >> newPrice;
            cin >> shares;
            StockRecord sr(id, company, price, shares);
            sr.setNewPrice(newPrice);
            cout << sr.value() << endl;
            cout << sr;
        }
    }
    else if(test == 3){
        cout << "=====TEST NA KLASATA Client=====" << endl;
        char companyID[12], companyName[50], clientName[50];
        int clientID, n, shares;
        double oldPrice, newPrice;
        bool flag = true;
        cin >> clientName;
        cin >> clientID;
        cin >> n;
        Client c(clientName, clientID);
        cout << "Konstruktor OK" << endl;
        for(int i = 0; i < n; ++i){
            cin >> companyID;
            cin >> companyName;
            cin >> oldPrice;
            cin >> newPrice;
            cin >> shares;
            StockRecord sr(companyID, companyName, oldPrice, shares);
            sr.setNewPrice(newPrice);
            c += sr;
            if(flag){
                cout << "Operator += OK" << endl;
                flag = false;
            }
        }
        cout << c;
        cout << "Operator << OK" << endl;
    }
    return 0;

}