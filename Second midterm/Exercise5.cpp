#include <iostream>
#include <cstring>
using namespace std;

#define MAX 50

enum typeC{standard=0,loyal=1,vip=2};
class Customer{
private:
    char name[50];
    char email[50];
    typeC type;
    int popust;
    int dopolnitelenPopust;
    int brojNaKupeniProizvodi;

public:
    Customer(){
        strcpy(name,"name");
    }

    Customer(char* name, char*email, typeC c, int brojprodukti){
        strcpy(this->name,name);
        strcpy(this->email,email);
        type=c;
        brojNaKupeniProizvodi=brojprodukti;
        if(type==loyal || type==vip){
        popust=10;
        dopolnitelenPopust=0;
        }
        if(type==vip) {
            dopolnitelenPopust = 20;
        }
        if(type==standard){
            popust=0;
            dopolnitelenPopust=0;
        }
    }

    Customer  &operator =(const Customer &other){
        if(this!=&other){
            strcpy(this->name,other.name);
            strcpy(this->email,other.email);
            type=other.type;
            brojNaKupeniProizvodi=other.brojNaKupeniProizvodi;
            popust=other.popust;
            dopolnitelenPopust=other.dopolnitelenPopust;
        }
        return *this;
    }

    friend ostream &operator<<(ostream &os, const Customer &other){
        os<<other.name<<endl<<other.email<<endl<<other.brojNaKupeniProizvodi<<endl;
        if(other.type==0){
            os<<"standard";
        }else if(other.type==1){
            os<<"loyal";
        }else os<<"vip";
        os<<" "<<other.popust+other.dopolnitelenPopust<<endl;
        return os;
    }

    const char *getName() const {
        return name;
    }

    const char *getEmail() const {
        return email;
    }

    typeC getType() const {
        return type;
    }

    int getPopust() const {
        return popust;
    }

    int getDopolnitelenPopust() const {
        return dopolnitelenPopust;
    }

    int getBrojNaKupeniProizvodi() const {
        return brojNaKupeniProizvodi;
    }

    void setDiscount1(int x){
        popust=x;
    }
    void setDiscount2(int x){
        dopolnitelenPopust=x;
    }

    void setType(typeC x){
        type=x;
    }

};

class UserExistsException{
public:
    UserExistsException(){

    }
    void print() {
    cout<<"The user already exists in the list!"<<endl;
    }
};

class FINKI_bookstore{
private:
    Customer* registeredCustomers;
    int numberOfCustomers;
public:
    FINKI_bookstore(){
        registeredCustomers=new Customer[0];
        numberOfCustomers=0;
    }


    FINKI_bookstore &operator +=(Customer c){
        Customer *custom = new Customer[numberOfCustomers+1];
        bool found=false;
        for(int i=0;i<numberOfCustomers;i++){

            if(strcmp(registeredCustomers[i].getEmail(),c.getEmail())==0){
                found=true;

            }
            custom[i]=registeredCustomers[i];
            
        }
        try{
            if(!found){

                custom[numberOfCustomers++]=c;
                delete[] registeredCustomers;

                registeredCustomers=custom;
            }
            else {
                throw UserExistsException();
            }
        }catch (UserExistsException e){
            e.print();
        }


        return *this;
    }

    FINKI_bookstore update(){
        for(int i=0;i<numberOfCustomers;i++){
            if(registeredCustomers[i].getBrojNaKupeniProizvodi()>5 && registeredCustomers[i].getType()==standard){
                registeredCustomers[i].setType(loyal);
                registeredCustomers[i].setDiscount1(10);
            }else if(registeredCustomers[i].getBrojNaKupeniProizvodi()>10 && registeredCustomers[i].getType()==loyal){
                registeredCustomers[i].setType(vip);
                registeredCustomers[i].setDiscount1(10);
                registeredCustomers[i].setDiscount2(20);
            }
        }
        return *this;
    }

    friend ostream &operator<<(ostream &os, const FINKI_bookstore &other){
        for(int i=0;i<other.numberOfCustomers;i++){
            cout<<other.registeredCustomers[i];
        }
        return os;
    }

    FINKI_bookstore setCustomers(Customer* x, int nums){
        delete [] registeredCustomers;
        numberOfCustomers=nums;
        registeredCustomers=new Customer[numberOfCustomers];

        for(int i=0;i<nums;i++){
            registeredCustomers[i]=x[i];

        }
        return *this;
    }
};

int main(){
    int testCase;
    cin >> testCase;

    char name[MAX];
    char email[MAX];
    int tC;
    int discount;
    int numProducts;


    if (testCase == 1){
        cout << "===== Test Case - Customer Class ======" << endl;
        cin.get();
        cin.getline(name,MAX);
        cin.getline(email,MAX);
        cin >> tC;
        cin >> numProducts;
        cout << "===== CONSTRUCTOR ======" << endl;
        Customer c(name, email, (typeC) tC, numProducts);
        cout << c;

    }

    if (testCase == 2){
        cout << "===== Test Case - Static Members ======" << endl;
        cin.get();
        cin.getline(name,MAX);
        cin.getline(email,MAX);
        cin >> tC;
        cin >> numProducts;
        cout << "===== CONSTRUCTOR ======" << endl;
        Customer c(name, email, (typeC) tC, numProducts);
        cout << c;

        c.setDiscount1(5);

        cout << c;
    }

    if (testCase == 3){
        cout << "===== Test Case - FINKI-bookstore ======" << endl;
        FINKI_bookstore fc;
        int n;
        cin >> n;
        Customer customers[MAX];
        for(int i = 0; i < n; ++i) {
            cin.get();
            cin.getline(name,MAX);
            cin.getline(email,MAX);
            cin >> tC;
            cin >> numProducts;
            Customer c(name, email, (typeC) tC, numProducts);
            customers[i] = c;
        }

        fc.setCustomers(customers, n);

        cout << fc <<endl;
    }

    if (testCase == 4){
        cout << "===== Test Case - operator+= ======" << endl;
        FINKI_bookstore fc;
        int n;
        cin >> n;
        Customer customers[MAX];
        for(int i = 0; i < n; ++i) {
            cin.get();
            cin.getline(name,MAX);
            cin.getline(email,MAX);
            cin >> tC;
            cin >> numProducts;
            Customer c(name, email, (typeC) tC, numProducts);
            customers[i] = c;
        }

        fc.setCustomers(customers, n);
        cout << "OPERATOR +=" << endl;
        cin.get();
        cin.getline(name,MAX);
        cin.getline(email,MAX);
        cin >> tC;
        cin >> numProducts;
        Customer c(name, email, (typeC) tC, numProducts);
        fc+=c;

        cout << fc;
    }

    if (testCase == 5){
        cout << "===== Test Case - operator+= (exception) ======" << endl;
        FINKI_bookstore fc;
        int n;
        cin >> n;
        Customer customers[MAX];
        for(int i = 0; i < n; ++i) {
            cin.get();
            cin.getline(name,MAX);
            cin.getline(email,MAX);
            cin >> tC;
            cin >> numProducts;
            Customer c(name, email, (typeC) tC, numProducts);
            customers[i] = c;
        }

        fc.setCustomers(customers, n);
        cout << "OPERATOR +=" << endl;
        cin.get();
        cin.getline(name,MAX);
        cin.getline(email,MAX);
        cin >> tC;
        cin >> numProducts;
        Customer c(name, email, (typeC) tC, numProducts);
        fc+=c;

        cout << fc;
    }

    if (testCase == 6){
        cout << "===== Test Case - update method  ======" << endl << endl;
        FINKI_bookstore fc;
        int n;
        cin >> n;
        Customer customers[MAX];
        for(int i = 0; i < n; ++i) {
            cin.get();
            cin.getline(name,MAX);
            cin.getline(email,MAX);
            cin >> tC;
            cin >> numProducts;
            Customer c(name, email, (typeC) tC, numProducts);
            customers[i] = c;
        }

        fc.setCustomers(customers, n);

        cout << "Update:" << endl;
        fc.update();
        cout << fc;
    }
    return 0;

}
