#include <iostream>
#include <cstring>
using namespace std;

enum TIP {academic=0,roman=1};

//YOUR CODE HERE:
class Book{
private:
    char name[30];
    int id;
    TIP type;
    double cena;
public:
    static int globalID;
    Book(){
        strcpy(name,"IME");
        type=academic;
        cena=99999;
    }
    Book(char * ime, int tip, double cenovnik){
        globalID++;
        id=globalID;
        strcpy(name,ime);
        type=static_cast<TIP>(tip);
        cena=cenovnik;
    }

    Book(const Book &other){
        strcpy(name,other.name);
        id=other.id;
        type=other.type;
        cena=other.cena;
    }

    friend ostream &operator<<(ostream &os, const Book &kniga){
        os<<kniga.getId()<<" - "<<kniga.getName()<<" ";
        if(kniga.getType()==0)os<<"academic";
        else os<<"roman";
        os<<" "<<kniga.getCena()<<endl;
        return os;
    }

    Book &operator +=(double broj){
        cena+=broj;
        return *this;
    }

    Book &operator =(const Book &other){
        if(this!=&other){
            strcpy(name,other.name);
            id=other.id;
            type=other.type;
            cena=other.cena;
        }
        return *this;
    }

    const char *getName() const;

    int getId() const;

    void setId(int id);

    TIP getType() const;

    void setType(TIP type);

    double getCena() const;

    void setCena(double cena);
};

int Book::globalID=777550;

const char *Book::getName() const {
    return name;
}

int Book::getId() const {
    return id;
}

void Book::setId(int id) {
    Book::id = id;
}

TIP Book::getType() const {
    return type;
}

void Book::setType(TIP type) {
    Book::type = type;
}

double Book::getCena() const {
    return cena;
}

void Book::setCena(double cena) {
    Book::cena = cena;
}


class BookStore{
private:
    char ime[20];
    Book * knigi;
    int brojNaSmetki;
public:

    BookStore(){
        strcpy(ime,"IME");
        brojNaSmetki=0;
        knigi= nullptr;
    }

    BookStore(char * name){
        strcpy(ime,name);
        brojNaSmetki=0;
        knigi= new Book[0];
    }

    BookStore(const BookStore& other) : brojNaSmetki(other.brojNaSmetki) {
        strcpy(ime, other.ime);
        knigi = new Book[brojNaSmetki];
        for (int i = 0; i < brojNaSmetki; ++i) {
            knigi[i] = other.knigi[i];
        }
    }

    ~BookStore() {
        delete[] knigi;
    }

    BookStore &operator+=(const Book kniga){
        for(int i=0;i<brojNaSmetki;i++){
            if(knigi[i].getId()==kniga.getId()){
                return *this;
            }
        }
        Book *temp = new Book[brojNaSmetki+1];
        for(int i=0;i<brojNaSmetki;i++){
            temp[i]=knigi[i];
        }
        temp[brojNaSmetki]=kniga;
        brojNaSmetki++;
        delete[] knigi;
        knigi= temp;
        return *this;
    }

    BookStore &operator=(const BookStore &other){
        if (this != &other) {
            delete[] knigi;
            brojNaSmetki = other.brojNaSmetki;
            strcpy(ime, other.ime);
            knigi = new Book[brojNaSmetki];
            for (int i = 0; i < brojNaSmetki; ++i) {
                knigi[i] = other.knigi[i];
            }
        }
        return *this;
    }

    friend ostream &operator<<(ostream &os, const BookStore &other){
        os<<other.ime<<endl;
        for(int i=0;i<other.brojNaSmetki;i++){
            cout<<other.knigi[i];
        }
        return os;
    }



    bool operator>(const BookStore &other) const{
        return (brojNaSmetki>other.brojNaSmetki);
    }

    void createMarketPrice(){
        for(int i=0;i<brojNaSmetki;i++){
            if(knigi[i].getType()==academic){
                knigi[i].setCena(knigi[i].getCena()+knigi[i].getCena()*5/100);
            }else if(knigi[i].getType()==roman){
                knigi[i].setCena(knigi[i].getCena()+knigi[i].getCena()*3/100);
            }
        }

    }

    const char *getIme() const {
        return ime;
    }

    Book *getKnigi() const {
        return knigi;
    }

    void setKnigi(Book *knigi) {
        BookStore::knigi = knigi;
    }

    int getBrojNaSmetki() const {
        return brojNaSmetki;
    }

    void setBrojNaSmetki(int brojNaSmetki) {
        BookStore::brojNaSmetki = brojNaSmetki;
    }

};

BookStore best(BookStore *prodavnici,int broj){
    int maksBroj=0;
    int index=0;
    for(int i=0;i<broj;i++){
        if(prodavnici[i].getBrojNaSmetki()>maksBroj){
            maksBroj=prodavnici[i].getBrojNaSmetki();
            index=i;
        }
    }
    return prodavnici[index];
}

int main() {
    int testCase;
    cin>>testCase;
    if(testCase==0)
    {
        cout<<"TESTING BOOK CONSTRUCTOR"<<endl;
        Book book1("Object-oriented programming",0,2300);
        Book book2("Discrete Mathematics",0,1800);
        Book book3("Crime and punishment",1,950);
        cout<<"TEST PASSED"<<endl;
    }else if(testCase==1)
    {
        cout<<"TESTING BOOK OPERATOR <<"<<endl;
        Book book1("Object-oriented programming",0,2300);
        Book book2("Discrete Mathematics",0,1800);
        Book book3("Crime and punishment",1,950);
        cout<<book1;
        cout<<book2;
        cout<<book3;
        cout<<"TEST PASSED"<<endl;
    } else if(testCase==2)
    {
        cout<<"TESTING BOOK OPERATOR +="<<endl;
        Book book1("Object-oriented programming",0,2300);
        Book book2("Discrete Mathematics",0,1800);
        Book book3("Crime and punishment",1,950);
        cout<<book1;
        cout<<book2;
        cout<<book3;
        book1+=200;
        book2+=300;
        book3+=150;
        cout<<"===== INCREASE ====="<<endl;
        cout<<book1;
        cout<<book2;
        cout<<book3;
        cout<<"TEST PASSED"<<endl;
    }else if(testCase==3)
    {
        cout<<"TESTING BOOKSTORE CONSTRUCTOR"<<endl;
        BookStore bookStore1("The Book Cellar");
        cout<<bookStore1;
        cout<<"TEST PASSED"<<endl;
    }else if(testCase==4)
    {
        cout<<"TESTING BOOKSTORE OPERATOR += and <<"<<endl;
        Book book1("Object-oriented programming",0,2300);
        Book book2("Discrete Mathematics",0,1800);
        Book book3("Crime and punishment",1,950);
        BookStore bookStore1("The Book Cellar");
        bookStore1+=book1;
        bookStore1+=book2;
        bookStore1+=book3;
        cout<<bookStore1;
        cout<<"TEST PASSED"<<endl;
    }
    else if(testCase==5)
    {
        cout<<"TESTING BOOKSTORE OPERATOR += and <<"<<endl;
        Book book1("Object-oriented programming",0,2300);
        Book book2("Discrete Mathematics",0,1800);
        Book book3("Crime and punishment",1,950);
        BookStore bookStore1("The Book Cellar");
        bookStore1+=book1;
        bookStore1+=book2;
        bookStore1+=book3;
        cout<<bookStore1;
        bookStore1+=book1;
        cout<<"TEST PASSED"<<endl;
    }
    else if(testCase==6)
    {
        cout<<"TESTING BOOKSTORE COPY-CONSTRUCTOR and OPERATOR ="<<endl;
        Book book1("Object-oriented programming",0,2300);
        Book book2("Discrete Mathematics",0,1800);
        Book book3("Crime and punishment",1,950);
        Book book4("Anna Karenina",1,1200);
        Book book5("Calculus 1",0,1320);
        BookStore bookStore1("The Book Cellar");
        bookStore1+=book1;
        bookStore1+=book2;
        bookStore1+=book3;
        BookStore bookStore2(bookStore1);
        BookStore bookStore4;
        {
            BookStore bookStore3("Word Wizardry Books");
            bookStore3+=book4;
            bookStore3+=book5;
            bookStore4=bookStore3;
        }
        cout<<bookStore2;
        cout<<bookStore4;
        cout<<"TEST PASSED"<<endl;

    }else if(testCase==7)
    {
        cout<<"TESTING BOOKSTORE OPERATOR > "<<endl;
        Book book1("Object-oriented programming",0,2300);
        Book book2("Discrete Mathematics",0,1800);
        Book book3("Crime and punishment",1,950);
        Book book4("Anna Karenina",1,1200);
        Book book5("Calculus 1",0,1320);
        BookStore bookStore1("The Book Cellar");
        bookStore1+=book1;
        bookStore1+=book2;
        bookStore1+=book3;
        BookStore bookStore3("Word Wizardry Books");
        bookStore3+=book4;
        bookStore3+=book5;
        if(bookStore1>bookStore3)
        {
            cout<<"TEST PASSED"<<endl;
        }
        else
        {
            cout<<"TEST FAILED"<<endl;
        }
    }else if(testCase==8)
    {
        cout<<"TESTING METHOD createMarketPrice()"<<endl;
        char name[30],name1[30];
        int type, numofBookStores, numberOfBooks;
        float price;
        cin>>numofBookStores;
        cin.ignore();
        BookStore bookStores[10];
        for(int i=0;i<numofBookStores;i++)
        {
            cin.getline(name,20);
            bookStores[i]=BookStore(name);
            cin>>numberOfBooks;
            cin.ignore();
            Book books[10];
            for(int j=0;j<numberOfBooks;j++)
            {
                cin >> name1 >> type >> price;
                cin.ignore();
                books[j]=Book(name1,type,price);
                bookStores[i]+=books[j];
            }
        }
        for(int i=0;i<numofBookStores;i++)
        {
            cout<<bookStores[i];
            cout<<"CREATED MARKET PRICES"<<endl;
            bookStores[i].createMarketPrice();
            cout<<bookStores[i];
        }

    }else if(testCase==9)
    {
        cout<<"TESTING METHOD best()"<<endl;
        char name[30],name1[30];
        int type, numofBookStores, numberOfBooks;
        float price;
        cin>>numofBookStores;
        cin.ignore();
        BookStore bookStores[10];
        for(int i=0;i<numofBookStores;i++)
        {
            cin.getline(name,20);
            bookStores[i]=BookStore(name);
            cin>>numberOfBooks;
            cin.ignore();
            Book books[10];
            for(int j=0;j<numberOfBooks;j++)
            {
                cin >> name1 >> type >> price;
                cin.ignore();
                books[j]=Book(name1,type,price);
                bookStores[i]+=books[j];
            }
        }
        cout<<best(bookStores,numofBookStores);
    }
    return 0;
}