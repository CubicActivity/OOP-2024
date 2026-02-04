#include <iostream>
#include <cstring>

using namespace std;
struct Vozenje{
    char ime[100];
    int traenje;
    float cena;
    int daliPopust;
};

struct ZabavenPark{
    char ime[100];
    char lokacija[100];
    Vozenje niza[100];
    int n;

};

void pecati(ZabavenPark *park,int n) {
    for(int j=0;j<n;j++){
        cout<<park[j].ime<<" "<<park[j].lokacija<<endl;
        for(int i=0;i<park[j].n;i++){
            cout<<park[j].niza[i].ime<<" "<<park[j].niza[i].traenje<<" ";
            printf("%.2f \n",park[j].niza[i].cena);
        }
    }


}

void najdobar_park(ZabavenPark *parkovi, int n){
    int index;
    int najgolemcount = 0;
    for(int j=0;j<n;j++) {
        int currPopusti=0;
        for (int i = 0; i < parkovi[j].n; i++) {
           if(parkovi[j].niza[i].daliPopust){
               currPopusti++;
           }
        }
        if(currPopusti>najgolemcount){

            najgolemcount=currPopusti;
            index=j;
        }else if(currPopusti==najgolemcount){
            int index2;
            int najgolemcount2 = 0;
                int currCount=0;
                for (int i = 0; i < parkovi[index].n; i++) {
                    currCount+=parkovi[index].niza[i].traenje;
                }
            int currCount2=0;
            for (int i = 0; i < parkovi[j].n; i++) {
                currCount2+=parkovi[j].niza[i].traenje;
            }
            if(currCount<currCount2){
                index=j;
                najgolemcount=currPopusti;
            }
            }
    }
    cout<<"Najdobar park: "<<parkovi[index].ime<<" "<<parkovi[index].lokacija;
}

int main()
{
    int i, j, n, broj;
    //kreiraj niza od maksimum 100 zabavni parkovi
    ZabavenPark ff[100];
    scanf("%d", &n);
    //citanje na podatocite
    for (i = 0; i < n; i++){
        //ime na festivalot
        scanf("%s", ff[i].ime);
        //mesto
        scanf("%s", ff[i].lokacija);
        //broj na filmovi
        scanf("%d", &ff[i].n);

        for (j = 0; j < ff[i].n; j++){
            scanf("%s", ff[i].niza[j].ime);  			/* Ime na filmot */
            scanf("%d", &ff[i].niza[j].traenje); 		/* Vremetraenje   */
            scanf("%f", &ff[i].niza[j].cena); 	/* Cena */
            scanf("%d", &ff[i].niza[j].daliPopust);	/* Popust */

        }


    }
    pecati(ff,n);
    najdobar_park(ff,n);

    return 0;
}
