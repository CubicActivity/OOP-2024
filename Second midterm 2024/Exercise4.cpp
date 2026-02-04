#include <iostream>
#include <cstring>

using namespace std;

//Your code here
class Museum{
protected:
    string name;
    string city;
    float ticketPrice;
    int weeklyWorkHours;
public:
    virtual void printDetail()=0;
    virtual float calculateTicketCost()=0;

    const string &getName() const {
        return name;
    }

    const string &getCity() const {
        return city;
    }

    float getTicketPrice() const {
        return ticketPrice;
    }

    int getWeeklyWorkHours() const {
        return weeklyWorkHours;
    }
};

class ScientificMuseum : public Museum{
private:
    bool interactiveExibits;
    int multimedia;
public:
    ScientificMuseum(string ime, string grad, float cena, int casovi, bool exhibits, int multi){
        name=ime;
        city=grad;
        ticketPrice=cena;
        weeklyWorkHours=casovi;
        interactiveExibits=exhibits;
        multimedia=multi;

    }
    float calculateTicketCost()override{
        float total=ticketPrice; 
        if(interactiveExibits)total*=1.12;
        for(int i=0;i<multimedia;i++){
            total+=6;

        }
        return total;
    }
    void printDetail()override{
        cout<<name<<" - (Scientific) "<<city<<" "<<multimedia<<" "<<calculateTicketCost()<<endl;
    }
};
class ArtMuseum : public Museum{
private:
bool amateurExibition;
int originalArtworks;
public:
ArtMuseum(string ime, string grad, float cena, int casovi,bool amateur, int og){
    name=ime;
    city=grad;
    ticketPrice=cena;
    weeklyWorkHours=casovi;
    amateurExibition=amateur;
    originalArtworks=og;
}

    float calculateTicketCost()override{
        float total=ticketPrice;
        if(amateurExibition)total*=0.82;
        for(int i=0;i<originalArtworks;i++)total+=3;
        return total;
    }
    void printDetail()override{
        cout<<name<<" - (Art) "<<city<<" "<<amateurExibition<<" "<<calculateTicketCost()<<endl;
    }

};


int findCheapestScientificMuseum(Museum **m, int n){
    int index;
    float lowestPrice;
    bool found=false;
    for(int i=0;i<n;i++){
        if(dynamic_cast<ScientificMuseum*>(m[i])){
            ScientificMuseum * muzej = dynamic_cast<ScientificMuseum*>(m[i]);
            if(!found){
                index=i;
                lowestPrice=muzej->calculateTicketCost();
                found=true;
            }else{
                if(muzej->calculateTicketCost()<lowestPrice){
                    index=i;
                    lowestPrice=muzej->calculateTicketCost();
                }else if(muzej->calculateTicketCost()==lowestPrice){
                    if(muzej->getWeeklyWorkHours()>m[index]->getWeeklyWorkHours()){
                        index=i;
                    }
                }
            }

        }
    }
    if(!found)return -1;
    else return index;
}


int main() {
    int n, testCase, type;
    cin >> testCase >> n;
    cin.ignore();

    Museum** m = new Museum*[n];

    for (int i = 0; i < n; ++i) {
        string name;
        string city;
        float base_price;
        int working_hours;

        cin >> type;
        cin.ignore();
        getline(cin, name);
        getline(cin, city);
        cin >> base_price;
        cin.ignore();
        cin >> working_hours;
        cin.ignore();

        if (type == 1) {
            bool interactive_shows;
            int multimedia_pres;

            cin >> interactive_shows >> multimedia_pres;
            cin.ignore();

            m[i] = new ScientificMuseum(name, city, base_price, working_hours, interactive_shows, multimedia_pres);
        } else {
            bool amateur_shows;
            int original_artwork;

            cin >> amateur_shows >> original_artwork;
            cin.ignore();

            m[i] = new ArtMuseum(name, city, base_price, working_hours, amateur_shows, original_artwork);
        }
    }

    if(testCase == 1){
        cout << "Abstract and child classes OK" << endl;
    }
    else if(testCase == 2){
        for(int i = 0; i < n; i++){
            cout << m[i]->calculateTicketCost() << endl;
        }
        cout << "calculateTicketCost method OK" << endl;
    }
    else if(testCase == 3){
        for(int i = 0; i < n; i++){
            m[i]->printDetail();
        }
        cout << "printDetail method OK" << endl;
    }
    else if(testCase == 4){
        int cheapest_sci_museum_index = findCheapestScientificMuseum(m, n);
        if(cheapest_sci_museum_index>=0){
            m[cheapest_sci_museum_index]->printDetail();
        }else{
            cout << "Scientific Museum not found in the array!"<<endl;
        }
        cout << "findCheapestOnlineOrder method OK" << endl;
    }


    for (int i = 0; i < n; ++i) {
        delete m[i];
    }

    delete[] m;

    return 0;
}