#include <iostream>
#include <cstring>
using namespace std;

class Book{
protected:
    char ISBN[20];
    char title[50];
    char author [30];
    float price;

public:
    Book(){

    }
    virtual bool operator > (Book & other)const{
        return price>other.price;
    }
    friend ostream &operator <<(ostream &os, Book other){
        cout<<other.ISBN<<": "<<other.title<<", "<<other.author<<" "<<other.price<<endl;
       return os;
    }


    float getPrice() const {
        return price;
    }

    void setISBN(char * isbn){
        strcpy(ISBN,isbn);
    }

    void setPrice(float price) {
        Book::price = price;
    }
};

class OnlineBook: public Book{
protected:
    char *url;
    int size;
public:
    OnlineBook(char* isbn1, char* title1, char* author1, float price1, char * url1,int size1){
        strcpy((ISBN),isbn1);
        strcpy(title,title1);
        strcpy(author,author1);
        price=price1;
        this->url = new char[strlen(url1)+1];
        strcpy(url,url1);
        size = size1;
        bookPrice();
    }

    void bookPrice(){
        if(size>20) {
            price *= 1.2;
        }
    }
};

class PrintBook: public Book{
protected:
    float weight;
    bool available;
public:
    PrintBook(char* isbn1, char* title1, char* author1, float price1, float weight1,bool available1){
        strcpy((ISBN),isbn1);
        strcpy(title,title1);
        strcpy(author,author1);
        price=price1;
        weight=weight1;
        available=available1;
        bookPrice();
    }
    void bookPrice(){
        if(weight>0.7) {
            price *= 1.15;
        }
    }
};

void mostExpensiveBook (Book** books, int n){
    int onlineTotal=0,printTotal=0;
    float maxPrice=0;
    int index=-1;
    for(int i=0;i<n;i++){
        if(dynamic_cast<OnlineBook*>(books[i]) != nullptr)
            onlineTotal++;
        else if(dynamic_cast<PrintBook*>(books[i]) != nullptr)
            printTotal++;
        if(books[i]->getPrice()> maxPrice){
            maxPrice=books[i]->getPrice();
            index=i;
        }
    }
    cout<<"FINKI-Education"<<endl;
    cout<<"Total number of online books: "<<onlineTotal<<endl;
    cout<<"Total number of print books: "<<printTotal<<endl;
    cout<<"The most expensive book is:"<<endl;
    cout<<*books[index]<<endl;
}


//Napishi gi klasite TUKA

int main(){

    char isbn[20], title[50], author[30], url[100];
    int size, tip;
    float price, weight;
    bool inStock;
    Book  **books;
    int n;

    int testCase;
    cin >> testCase;

    if (testCase == 1){
        cout << "====== Testing OnlineBook class ======" << endl;
        cin >> n;
        books = new Book *[n];

        for (int i = 0; i < n; i++){
            cin >> isbn;
            cin.get();
            cin.getline(title, 50);
            cin.getline(author, 30);
            cin >> price;
            cin >> url;
            cin >> size;
            cout << "CONSTRUCTOR" << endl;
            books[i] = new OnlineBook(isbn, title, author, price, url, size);
            cout << "OPERATOR <<" << endl;
            cout << *books[i];
        }
        cout << "OPERATOR >" << endl;
        cout << "Rezultat od sporedbata e: " << endl;
        if (*books[0] > *books[1])
            cout << *books[0];
        else
            cout << *books[1];
    }
    if (testCase == 2){
        cout << "====== Testing OnlineBook CONSTRUCTORS ======" << endl;
        cin >> isbn;
        cin.get();
        cin.getline(title, 50);
        cin.getline(author, 30);
        cin >> price;
        cin >> url;
        cin >> size;
        cout << "CONSTRUCTOR" << endl;
        OnlineBook ob1(isbn, title, author, price, url, size);
        cout << ob1 << endl;
        cout << "COPY CONSTRUCTOR" << endl;
        OnlineBook ob2(ob1);
        cin >> isbn;
        ob2.setISBN(isbn);
        cout << ob1 << endl;
        cout << ob2 << endl;
        cout << "OPERATOR =" << endl;
        ob1 = ob2;
        cin >> isbn;
        ob2.setISBN(isbn);
        cout << ob1 << endl;
        cout << ob2 << endl;
    }
    if (testCase == 3){
        cout << "====== Testing PrintBook class ======" << endl;
        cin >> n;
        books = new Book *[n];

        for (int i = 0; i < n; i++){
            cin >> isbn;
            cin.get();
            cin.getline(title, 50);
            cin.getline(author, 30);
            cin >> price;
            cin >> weight;
            cin >> inStock;
            cout << "CONSTRUCTOR" << endl;
            books[i] = new PrintBook(isbn, title, author, price, weight, inStock);
            cout << "OPERATOR <<" << endl;
            cout << *books[i];
        }
        cout << "OPERATOR >" << endl;
        cout << "Rezultat od sporedbata e: " << endl;
        if (*books[0] > *books[1])
            cout << *books[0];
        else
            cout << *books[1];
    }
    if (testCase == 4){
        cout << "====== Testing method mostExpensiveBook() ======" << endl;
        cin >> n;
        books = new Book *[n];

        for (int i = 0; i<n; i++){

            cin >> tip >> isbn;
            cin.get();
            cin.getline(title, 50);
            cin.getline(author, 30);
            cin >> price;
            if (tip == 1) {

                cin >> url;
                cin >> size;

                books[i] = new OnlineBook(isbn, title, author, price, url, size);

            }
            else {
                cin >> weight;
                cin >> inStock;

                books[i] = new PrintBook(isbn, title, author, price, weight, inStock);
            }
        }

        mostExpensiveBook(books, n);
    }

    for (int i = 0; i<n; i++) delete books[i];
    delete[] books;
    return 0;
}
