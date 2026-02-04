#include <iostream>
#include <cstring>

using namespace std;

struct Laptop{
    char marka[100];
    float goleminaMonitor;
    bool touchscreen;
    int cena;
};

struct ITStore{
    char ime[100];
    char lokacija[100];
    Laptop laptopi[100];
    int brojNaLaptopi;
};

void print(ITStore prodavnica){
    cout<<prodavnica.ime<<" "<<prodavnica.lokacija<<endl;
    for(int i=0;i<prodavnica.brojNaLaptopi;i++){
        cout<<prodavnica.laptopi[i].marka<<" "<<prodavnica.laptopi[i].goleminaMonitor<<" "<<prodavnica.laptopi[i].cena<<endl;
    };
}

void najeftina_ponuda(ITStore prodavnici[],int n){
    int minimal;
    int storeIndex;
    for(int i=0;i<n;i++){
        for(int j=0;j<prodavnici[i].brojNaLaptopi;j++){
            if(prodavnici[i].laptopi[j].touchscreen && prodavnici[i].laptopi[j].cena<minimal){

                minimal=prodavnici[i].laptopi[j].cena;
                storeIndex=i;
            }else if(prodavnici[i].laptopi[j].touchscreen && !minimal){
                minimal=prodavnici[i].laptopi[j].cena;
                storeIndex=i;
            }
        }

    }
    cout<<"Najeftina ponuda ima prodavnicata:"<<endl;
    cout<<prodavnici[storeIndex].ime<<" "<<prodavnici[storeIndex].lokacija<<endl;
    cout<<"Najniskata cena iznesuva: "<<minimal;

}

//classes go here



int main() {
    ITStore s[100];
    int n;
    scanf("%d",&n); //broj na IT prodavnici

    //vnesuvanje na prodavnicite edna po edna, zaedno so raspolozlivite laptopvi vo niv
    for(int i=0;i<n;i++){
        cin>>s[i].ime;
        cin>>s[i].lokacija;
        cin>>s[i].brojNaLaptopi;
        for(int j=0;j<s[i].brojNaLaptopi;j++){
            cin>>s[i].laptopi[j].marka;
            cin>>s[i].laptopi[j].goleminaMonitor;
            cin>>s[i].laptopi[j].touchscreen;
            cin>>s[i].laptopi[j].cena;
        }
    }


    //pecatenje na site prodavnici
    for(int i=0;i<n;i++){
        print(s[i]);
    }


    //povik na glavnata metoda
    najeftina_ponuda(s, n);

    return 0;
}