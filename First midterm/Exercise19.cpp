#include <iostream>
#include <cstring>
using namespace std;


// vashiot kod ovde
class IceCream{
private:
    char * ime;
    char sostav [100];
    float cena;
    int popust;

    void copy_icecream(const IceCream &other){
        ime= new char[strlen(other.ime)+1];
        strcpy(ime, other.ime);
        strcpy(sostav,other.sostav);
        cena=other.cena;
        popust=other.popust;
    };

public:

     IceCream(const char * name="",const char * ingr="",const float price=0,const int pop=0){
        ime= new char[strlen(name)+1];
        strcpy(ime, name);
        strcpy(sostav, ingr);
        cena=price;
        popust=pop;
    }

    IceCream(const IceCream & other){
        copy_icecream(other);
    }

    ~IceCream(){
        delete[] ime;
    }

    IceCream &operator=(const IceCream &other){
         if(this!=&other){
             delete [] ime;
             copy_icecream(other);
         }return *this;
     }

    friend ostream &operator<<(ostream &os, IceCream &other){
        os<<other.ime<<": "<<other.sostav<<" "<<other.cena;
        if(other.popust>0){
            os<<" ("<<other.cena-(other.cena*other.popust)/100<<")";
        }
        return os;
    }

    IceCream &operator ++(){
        this->popust+=5;
        return *this;
    }

    IceCream &operator +(char * niza){

        int len = strlen(this->ime);
        len+=strlen(niza);

        char * temp = new char[len];
        strcat(temp, this->ime);
        strcat(temp, " + ");
        strcat(temp, niza);
        strcpy(this->ime, temp);
        this->cena+=10;

        return *this;
    }

    void setDiscount(int discount){
        if(discount<0)discount=0;
        if(discount>100)discount=100;
        popust=discount;
    }

    void setName(char * name){
        delete[] ime;
        ime = new char[strlen(name)+1];
        strcpy(ime,name);

    }

};

class IceCreamShop{
private:
char ime[50];
IceCream * sladoledi;
int brojNaSladoledi;

void copy_icecreamshop(const IceCreamShop &shop){
    strcpy(ime, shop.ime);
    sladoledi= new IceCream[shop.brojNaSladoledi];
    this->brojNaSladoledi=shop.brojNaSladoledi;
    for(int i=0;i<brojNaSladoledi;i++){
        sladoledi[i]=shop.sladoledi[i];
    }
};

public:
    IceCreamShop(){
        strcpy(ime,"ime");
        sladoledi=nullptr;
        brojNaSladoledi=0;
    }

    IceCreamShop(const char * name="ime",const IceCream *slad=nullptr,const int broj=0){
        strcpy(ime,name);
        sladoledi=nullptr;
        brojNaSladoledi=broj;
    }

    IceCreamShop(const IceCreamShop &shop){
        copy_icecreamshop(shop);
    }
    ~IceCreamShop(){
        delete [] sladoledi;
    }

    IceCreamShop &operator=(const IceCreamShop &shop){
        if(this!=&shop){
            delete [] sladoledi;
            copy_icecreamshop(shop);
        }return *this;
    }

    IceCreamShop &operator+=(const IceCream &sladoled){
        IceCream *temp = new IceCream[brojNaSladoledi+1];
        for(int i=0;i<brojNaSladoledi;i++){
            temp[i]=sladoledi[i];
        }
        temp[brojNaSladoledi++]=sladoled;
        delete [] sladoledi;
        sladoledi=temp;

        return *this;
    }

    friend ostream &operator<<(ostream &os, const IceCreamShop &shop){
        os<<shop.ime<<endl;
        for(int i=0;i<shop.brojNaSladoledi;i++){
            if(i!=shop.brojNaSladoledi-1)
            os<<shop.sladoledi[i]<<endl;
            else os<<shop.sladoledi[i];
        }
        cout<<endl;
        return os;
    }



};

// zabraneto e menuvanje na main funkcijata

int main() {
    char name[100];
    char ingr[100];
    float price;
    int discount;

    int testCase;

    cin >> testCase;
	cin.get();
    if(testCase == 1) {
        cout << "====== TESTING IceCream CLASS ======" << endl;
        cin.getline(name,100);
        cin.getline(ingr,100);
        cin >> price;
        cin >> discount;
        cout << "CONSTRUCTOR" << endl;
        IceCream ic1(name, ingr, price);
        ic1.setDiscount(discount);
        cin.get();
        cin.getline(name,100);
        cin.getline(ingr,100);
        cin >> price;
        cin >> discount;
        IceCream ic2(name, ingr, price);
        ic2.setDiscount(discount);
        cout << "OPERATOR <<" << endl;
        cout << ic1 << endl;
        cout << ic2 << endl;
        cout << "OPERATOR ++" << endl;
        ++ic1;
        cout << ic1 << endl;
        cout << "OPERATOR +" << endl;
        IceCream ic3 = ic2 + "chocolate";
        cout << ic3 << endl;
    } else if(testCase == 2) {
        cout << "====== TESTING IceCream CONSTRUCTORS ======" << endl;
        cin.getline(name,100);
        cin.getline(ingr,100);
        cin >> price;
        cout << "CONSTRUCTOR" << endl;
        IceCream ic1(name, ingr, price);
        cout << ic1 << endl;
        cout << "COPY CONSTRUCTOR" << endl;
        IceCream ic2(ic1);
        cin.get();
        cin.getline(name,100);
        ic2.setName(name);
        cout << ic1 << endl;
        cout << ic2 << endl;
        cout << "OPERATOR =" << endl;
        ic1 = ic2;
        cin.getline(name,100);
        ic2.setName(name);
        cout << ic1 << endl;
        cout << ic2 << endl;

        cin >> discount;
        ic1.setDiscount(discount);


    } else if(testCase == 3) {
        cout << "====== TESTING IceCreamShop ======" << endl;
        char icsName[50];
        cin.getline(icsName,100);
        cout << "CONSTRUCTOR" << endl;
        IceCreamShop ics(icsName);
        int n;
        cin >> n;
        cout << "OPERATOR +=" << endl;
        for(int i = 0; i < n; ++i) {
            cin.get();
            cin.getline(name,100);
        	cin.getline(ingr,100);
            cin >> price;
            IceCream ic(name, ingr, price);
            ics += ic;
        }
        cout << ics;
    } else if(testCase == 4) {
        cout << "====== TESTING IceCreamShop CONSTRUCTORS ======" << endl;
        char icsName[50];
        cin.getline(icsName,100);
        IceCreamShop ics(icsName);
        int n;
        cin >> n;
        for(int i = 0; i < n; ++i) {
            cin.get();
            cin.getline(name,100);
        	cin.getline(ingr,100);
            cin >> price;
            IceCream ic(name, ingr, price);
            ics += ic;
        }
        IceCream x("FINKI fruits", "strawberry ice cream, raspberry ice cream, blueberry ice cream", 60);
        IceCreamShop icp = ics;
        ics+=x;
        cout << ics << endl;
        cout << icp << endl;
    }


    return 0;
}
