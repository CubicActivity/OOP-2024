#include <cstring>
#include <iostream>
using namespace std;

// Your Code goes here

class Pizza{
protected:
    char name[20];
    char ingredients[100];
    double basePrice;
public:
    Pizza(char *name, char * ingr, double price){
        strcpy(this->name,name);
        strcpy(this->ingredients,ingr);
        basePrice=price;
    }
    bool operator <(Pizza &other){
        return (price()<other.price());
    }
    virtual double price()=0;
    friend ostream &operator<<(ostream &os,  Pizza &other){
        os<<"SUS";
        return os;
    }
};

enum Size{mala=0,golema=1,familijarna=2};
class FlatPizza : public Pizza{
private:
    Size golemina;
public:
    FlatPizza(char *name, char *ingr, double price, char *ime, char *sostojki, double osnovnaCena, Size golemina)
            : Pizza(name, ingr, price) {
        this->golemina=golemina;
    }

    FlatPizza(char *name, char *ingr, double price): Pizza(name,ingr,price){
        golemina=mala;
    }

    FlatPizza(char *name, char *ingr, double price, Size s): Pizza(name,ingr,price){
        golemina=s;
    }

    double price(){
        if(golemina==mala){
            return basePrice*1.1;
        }else if(golemina==golema){
            return basePrice*1.2;
        }else {
            return basePrice*1.3;
        }
    }

    friend ostream &operator<<(ostream &os, FlatPizza &other){
        os<<other.name<<": "<<other.ingredients<<", ";
        if(other.golemina==mala){
            os<<"small";
        }else if(other.golemina==golema){
            os<<"large";
        }else os<<"family";
        os<<" - "<<other.price()<<endl;
        return os;
    }

    Size getGolemina() const {
        return golemina;
    }
};

class FoldedPizza: public Pizza{
private:
    bool whiteflour;

public:
    FoldedPizza(char *name, char *ingr, double price, char *ime, char *sostojki, double osnovnaCena, bool belo)
            : Pizza(name, ingr, price) {
        whiteflour=belo;
    }

    FoldedPizza(char *name, char *ingr, double price): Pizza(name, ingr, price){
        whiteflour= true;
    }

    double price(){
        if(whiteflour)return basePrice*1.1;
        else return basePrice*1.3;
    }

    friend ostream &operator<<(ostream &os, FoldedPizza &other){
        os<<other.name<<": "<<other.ingredients<<", ";
        if(other.whiteflour)os<<"wf";
        else os<<"nwf";
        os<<" - "<<other.price()<<endl;
        return os;
    }

    void setWhiteFlour(bool x){
        whiteflour=x;
    }

    bool isWhiteflour() const {
        return whiteflour;
    }
};

void expensivePizza(Pizza **arr, int num){
    int index=0;
    double mostExpensive=arr[0]->price();
    for(int i=0;i<num;i++){
    if(arr[i]->price()>mostExpensive){
        mostExpensive=arr[i]->price();
        index=i;
    }
    }
    if(FlatPizza* flatpizza = dynamic_cast<FlatPizza*>(arr[index])){
        cout<<*flatpizza;
    }
    else if(FoldedPizza* foldedPizza= dynamic_cast<FoldedPizza*>(arr[index])) {
        cout << * foldedPizza;
    }

}

#include <cstring>
#include <iostream>
using namespace std;

// Your Code goes here


// Testing

int main() {
    int test_case;
    char name[20];
    char ingredients[100];
    float inPrice;
    Size size;
    bool whiteFlour;

    cin >> test_case;
    if (test_case == 1) {
        // Test Case FlatPizza - Constructor, operator <<, price
        cin.get();
        cin.getline(name,20);
        cin.getline(ingredients,100);
        cin >> inPrice;
        FlatPizza fp(name, ingredients, inPrice);
        cout << fp;
    } else if (test_case == 2) {
        // Test Case FlatPizza - Constructor, operator <<, price
        cin.get();
        cin.getline(name,20);
        cin.getline(ingredients,100);
        cin >> inPrice;
        int s;
        cin>>s;
        FlatPizza fp(name, ingredients, inPrice, (Size)s);
        cout << fp;

    } else if (test_case == 3) {
        // Test Case FoldedPizza - Constructor, operator <<, price
        cin.get();
        cin.getline(name,20);
        cin.getline(ingredients,100);
        cin >> inPrice;
        FoldedPizza fp(name, ingredients, inPrice);
        cout << fp;
    } else if (test_case == 4) {
        // Test Case FoldedPizza - Constructor, operator <<, price
        cin.get();
        cin.getline(name,20);
        cin.getline(ingredients,100);
        cin >> inPrice;
        FoldedPizza fp(name, ingredients, inPrice);
        fp.setWhiteFlour(false);
        cout << fp;

    } else if (test_case == 5) {
        // Test Cast - operator <, price
        int s;

        cin.get();
        cin.getline(name,20);
        cin.getline(ingredients,100);
        cin >> inPrice;
        cin>>s;
        FlatPizza *fp1 = new FlatPizza(name, ingredients, inPrice, (Size)s);
        cout << *fp1;

        cin.get();
        cin.getline(name,20);
        cin.getline(ingredients,100);
        cin >> inPrice;
        cin>>s;
        FlatPizza *fp2 = new FlatPizza(name, ingredients, inPrice, (Size)s);
        cout << *fp2;

        cin.get();
        cin.getline(name,20);
        cin.getline(ingredients,100);
        cin >> inPrice;
        FoldedPizza *fp3 = new FoldedPizza(name, ingredients, inPrice);
        cout << *fp3;

        cin.get();
        cin.getline(name,20);
        cin.getline(ingredients,100);
        cin >> inPrice;
        FoldedPizza *fp4 = new FoldedPizza(name, ingredients, inPrice);
        fp4->setWhiteFlour(false);
        cout << *fp4;

        cout<<"Lower price: "<<endl;
        if(*fp1<*fp2)
            cout<<fp1->price()<<endl;
        else cout<<fp2->price()<<endl;

        if(*fp1<*fp3)
            cout<<fp1->price()<<endl;
        else cout<<fp3->price()<<endl;

        if(*fp4<*fp2)
            cout<<fp4->price()<<endl;
        else cout<<fp2->price()<<endl;

        if(*fp3<*fp4)
            cout<<fp3->price()<<endl;
        else cout<<fp4->price()<<endl;

    } else if (test_case == 6) {
        // Test Cast - expensivePizza
        int num_p;
        int pizza_type;

        cin >> num_p;
        Pizza **pi = new Pizza *[num_p];
        for (int j = 0; j < num_p; ++j) {

            cin >> pizza_type;
            if (pizza_type == 1) {
                cin.get();
                cin.getline(name,20);

                cin.getline(ingredients,100);
                cin >> inPrice;
                int s;
                cin>>s;
                FlatPizza *fp = new FlatPizza(name, ingredients, inPrice, (Size)s);
                cout << (*fp);
                pi[j] = fp;
            }
            if (pizza_type == 2) {

                cin.get();
                cin.getline(name,20);
                cin.getline(ingredients,100);
                cin >> inPrice;
                FoldedPizza *fp =
                        new FoldedPizza (name, ingredients, inPrice);
                if(j%2)
                    (*fp).setWhiteFlour(false);
                cout << (*fp);
                pi[j] = fp;

            }
        }

        cout << endl;
        cout << "The most expensive pizza:\n";
        expensivePizza(pi,num_p);


    }
    return 0;
}
