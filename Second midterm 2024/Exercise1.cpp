#include <iostream>
#include <cstring>
#include <fstream>
using namespace std;

class NoProductFoundException {
};

class Product {
private:
    string name;
    string category;
    int price;
    int quantity;
public:
    Product() {
        name = "";
        category = "";
        price = 0;
        quantity = 0;
    }

    Product(string name, string category, int price, int quantity) {
        this->name = name;
        this->category = category;
        this->price = price;
        this->quantity = quantity;
    }

    string getCategory() const {
        return category;
    }

    int totalPrice() const {
        return price * quantity;
    }

    friend ostream &operator<<(ostream &out, const Product &p) {
        out << p.name << " (" << p.category << ") "
            << p.quantity << " x " << p.price
            << " = " << p.totalPrice();
        return out;
    }
};

class Store {
private:
    Product *products;
    int size;
public:
    Store() {
        products = nullptr;
        size = 0;
    }

    Store(const Store &s) {
        size = s.size;
        products = new Product[size];
        for (int i = 0; i < size; i++) {
            products[i] = s.products[i];
        }
    }

    Store &operator=(const Store &s) {
        if (this != &s) {
            delete[] products;
            size = s.size;
            products = new Product[size];
            for (int i = 0; i < size; i++) {
                products[i] = s.products[i];
            }
        }
        return *this;
    }

    ~Store() {
        delete[] products;
    }

    Store &operator+=(const Product &p) {
        Product *tmp = new Product[size + 1];
        for (int i = 0; i < size; i++) {
            tmp[i] = products[i];
        }
        tmp[size++] = p;
        delete[] products;
        products = tmp;
        return *this;
    }

    Store fromCategory(string &category) {
        Store result;
        for (int i = 0; i < size; i++) {
            if (products[i].getCategory() == category) {
                result += products[i];
            }
        }
        if (result.size == 0) {
            throw NoProductFoundException();
        }
        return result;
    }

    friend ostream &operator<<(ostream &out, const Store &s) {
        for (int i = 0; i < s.size; i++) {
            out << s.products[i] << endl;
        }
        return out;
    }
};

void wtf() {
    ofstream fout("input.txt");
    string line;
    while (getline(cin, line)) {
        if (line == "----") {
            break;
        }
        fout << line << endl;
    }
}

void rff(string path) {
    ifstream fin(path);
    string line;
    while (getline(fin, line)) {
        cout << line << endl;
    }
}

int main() {

    wtf();

    Store s;

    // Читање од input.txt
    ifstream fin("input.txt");
    string name, category;
    int price, quantity;

    while (getline(fin, name)) {
        getline(fin, category);
        fin >> price;
        fin >> quantity;
        fin.ignore();

        Product p(name, category, price, quantity);
        s += p;
    }

    // DO NOT MODIFY
    string filterCategory;
    cin >> filterCategory;
    // DO NOT MODIFY

    // output1.txt
    ofstream fout1("output1.txt");
    fout1 << s;
    fout1.close();

    // output2.txt
    ofstream fout2("output2.txt");
    try {
        Store filtered = s.fromCategory(filterCategory);
        fout2 << filtered;
    } catch (NoProductFoundException &) {
        cout << "No products from category " << filterCategory
             << " were found in the store" << endl;
    }
    fout2.close();

    // DO NOT MODIFY
    cout << "All products:" << endl;
    rff("output1.txt");
    cout << "Products from category " << filterCategory << ": " << endl;
    rff("output2.txt");

    return 0;
}
