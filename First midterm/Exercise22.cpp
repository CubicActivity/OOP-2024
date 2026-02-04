#include <iostream>
#include <cstring>
using namespace std;


//место за вашиот код
struct Proizvod{
    char kod[20];
    int cena;
    int dostapniPr;
};

struct Narachka{
    char ime[15];
    Proizvod proizvodi[10];
    int brojki[10];
    int n;
};

void pecatiFaktura(Narachka n){
    cout<<"Faktura za "<<n.ime<<endl;
    int sum=0;
    bool ok=true;
    for(int i=0;i<n.n;i++){
        if(n.proizvodi[i].dostapniPr < n.brojki[i]){
            cout<< "Fakturata ne moze da se izgotvi"<<endl;
            ok=false;
            break;
        }
        if(!ok)break;

    }
    if(ok){


        for(int i=0;i<n.n-1;i++){
            if(n.proizvodi[i].kod[0]>n.proizvodi[i+1].kod[0]){
                Proizvod temp = n.proizvodi[i];
                n.proizvodi[i]=n.proizvodi[i+1];
                n.proizvodi[i+1]=temp;


                continue;
            }
            if(n.proizvodi[i].kod[1]>n.proizvodi[i+1].kod[1]){
                Proizvod temp = n.proizvodi[i];
                n.proizvodi[i]=n.proizvodi[i+1];
                n.proizvodi[i+1]=temp;


                continue;
            }
        }

        //after sorted alphabetically
     for(int i=0;i<n.n;i++){
         sum+=n.proizvodi[i].cena*n.brojki[i];
         cout<<n.proizvodi[i].kod<<" "<<n.proizvodi[i].cena<<" "<<n.brojki[i]<<" "<<n.brojki[i]*n.proizvodi[i].cena<<endl;
         n.proizvodi[i].dostapniPr-=n.brojki[i];
     }

     cout<<"Vkupnata suma na fakturata e "<<sum<<endl;
    }
}


int main() {

    Narachka narachka;

    cin>>narachka.ime;
    // внеси го името лицето кое ја прави нарачката
    cin>>narachka.n;
    // внеси го бројот на порачани производи во нарачката

    int i;
    //за секој од нарачаните производи се внесуваат информации
    for (i = 0; i < narachka.n; ++i) {
        // внеси код
        cin>>narachka.proizvodi[i].kod;
        cin>>narachka.proizvodi[i].cena;
        cin>>narachka.proizvodi[i].dostapniPr;
        // внеси единицчна цена
        // внеси број на производи во магацин
    }
    //за секој производ се внесува колку такви производи се порачани во нарачката
    int j;
    for (j = 0; j < narachka.n; ++j) {
        cin>>narachka.brojki[j];
        //се внесува број на производи во нарачката
    }


    // повик на функцијата pecatiFaktura
    pecatiFaktura(narachka);

    return 0;
}