#include <iostream>
#include <cstring>
#include <string>

using namespace std;

//Your code here
class Library{
protected:
    string name;
    string city;
    float monthlyPrice;
    bool WorksOnWeekend;
public:
    virtual void printDetail()=0;
    virtual float calculateMembershipCardCost()=0;

    const string &getName() const {
        return name;
    }

    void setName(const string &name) {
        Library::name = name;
    }

    const string &getCity() const {
        return city;
    }

    void setCity(const string &city) {
        Library::city = city;
    }

    bool isWorksOnWeekend() const {
        return WorksOnWeekend;
    }

    void setWorksOnWeekend(bool worksOnWeekend) {
        WorksOnWeekend = worksOnWeekend;
    }
};

class AcademicLibrary : public Library{
private:
    bool researchOpportunities;
    int specializedMagazines;
public:

    AcademicLibrary(string name,string city,float base_price,bool weekend_working,bool open_cooperation,int specialized_articles){
        this->name=name;
        this->city=city;
        monthlyPrice=base_price;
        this->WorksOnWeekend=weekend_working;
        researchOpportunities=open_cooperation;
        specializedMagazines=specialized_articles;
    }

     float  calculateMembershipCardCost()override{
        float total=monthlyPrice;
        if(researchOpportunities){
            total*=1.24;
        }
        for(int i=0;i<specializedMagazines;i++){
            total+=6;
        }
         return total;
    }

    void printDetail()override{
        cout<<name<<" - (Academic) "<<city<<" "<<specializedMagazines<<" "<<calculateMembershipCardCost()<<endl;
     }
};

class NationalLibrary : public Library{
private:
    bool culturalEducationalPrograms;
    int nationalWritings;
public:

    NationalLibrary(string name,string city,float base_price,bool weekend_working,bool educational,int national){
        this->name=name;
        this->city=city;
        monthlyPrice=base_price;
        this->WorksOnWeekend=weekend_working;
        culturalEducationalPrograms=educational;
        nationalWritings=national;
    }

    float  calculateMembershipCardCost()override{
        float total=monthlyPrice;
        if(culturalEducationalPrograms){
            total*=0.93;
        }
        for(int i=0;i<nationalWritings;i++){
            total+=15;
        }
        return total;
    }

    void printDetail()override{
        cout<<name<<" - (National) "<<city<<" "<<nationalWritings<<" "<<calculateMembershipCardCost()<<endl;
    }

};

int findMostExpensiveNationalLibrary(Library **l, int n){
    int index;
    double mostExpensive=-1;
    for(int i=0;i<n;i++){
        if(dynamic_cast<NationalLibrary*>(l[i])){
            NationalLibrary *lib = dynamic_cast<NationalLibrary*>(l[i]);

            if(lib->calculateMembershipCardCost()>mostExpensive){
                mostExpensive=lib->calculateMembershipCardCost();
                index=i; 
            }else if(lib->calculateMembershipCardCost()==mostExpensive){
                if(lib->isWorksOnWeekend()){
                    index=i;
                    mostExpensive=lib->calculateMembershipCardCost();
                }
            }
        }
    }
    if(mostExpensive==-1)return -1;
    else return index;
}


int main() {
    int n, testCase, type;
    cin >> testCase >> n;
    cin.ignore();

    Library** m = new Library*[n];

    for (int i = 0; i < n; ++i) {
        string name;
        string city;
        float base_price;
        bool weekend_working;

        cin >> type;
        cin.ignore();
        getline(cin, name);
        getline(cin, city);
        cin >> base_price;
        cin.ignore();
        cin >> weekend_working;
        cin.ignore();

        if (type == 1) {
            bool open_cooperation;
            int specialized_articles;

            cin >> open_cooperation >> specialized_articles;
            cin.ignore();

            m[i] = new AcademicLibrary(name, city, base_price, weekend_working, open_cooperation, specialized_articles);
        } else {
            bool cultural_program;
            int national_articles;

            cin >> cultural_program >> national_articles;
            cin.ignore();

            m[i] = new NationalLibrary(name, city, base_price, weekend_working, cultural_program, national_articles);
        }
    }

    if(testCase == 1){
        cout << "Abstract and child classes OK" << endl;
    }
    else if(testCase == 2){
        for(int i = 0; i < n; i++){
            cout << m[i]->calculateMembershipCardCost() << endl;
        }
        cout << "calculateMembershipCardCost method OK" << endl;
    }
    else if(testCase == 3){
        for(int i = 0; i < n; i++){
            m[i]->printDetail();
        }
        cout << "printDetail method OK" << endl;
    }
    else if(testCase == 4){
        int most_expensive_nat_lib_index = findMostExpensiveNationalLibrary(m, n);
        if(most_expensive_nat_lib_index>=0){
            m[most_expensive_nat_lib_index]->printDetail();
        }else{
            cout << "National Library not found in the array!"<<endl;
        }
        cout << "findMostExpensiveNationalLibrary method OK" << endl;
    }


    for (int i = 0; i < n; ++i) {
        delete m[i];
    }

    delete[] m;

    return 0;
}
