#include<iostream>
#include <cstring>

using namespace std;

struct Pacient{
    char ime;
    int zdrastveno;
    int pregledi;
};

struct doktor{
    char ime[100];
    int br_pac;
    Pacient niza[200];
    float cena;
};

void najuspesen_doktor(doktor *doktor, int n){
    int largestSum=0;
    int largestPrivateSum=0;
    int index=-1;
    int maxPregledi=0;
    int privatnoPregledi=0;
    int sum=0;
    int privateSum=0;
    int pregledi=0;
    int privatni=0;
    for(int i=0;i<n;i++){
        sum=0;
        privateSum=0;
         pregledi=0;
         privatni=0;
        for(int j=0;j<doktor[i].br_pac;j++) {
            pregledi += doktor[i].niza[j].pregledi;
            if (!doktor[i].niza[j].zdrastveno) {
                privatni += doktor[i].niza[j].pregledi;
                privateSum += doktor[i].niza[j].pregledi * doktor[i].cena;
            }
            sum += doktor[i].niza[j].pregledi * doktor[i].cena;
        }
            if(privateSum>largestPrivateSum){
                index=i;
                largestSum=sum;
                maxPregledi=pregledi;
                privatnoPregledi=privatni;
                largestPrivateSum=privateSum;

            }
            if(privateSum==largestPrivateSum){
                if(pregledi > maxPregledi ){
                    index=i;
                    maxPregledi=pregledi;
                    privatnoPregledi=privatni;
                    largestPrivateSum=privateSum;
                }
            }



    }
    cout<<doktor[index].ime<<" ";
    printf("%.2f",privatnoPregledi*doktor[index].cena);
    cout<<" "<<maxPregledi<<endl;
};

int main()
{
    int i, j, n, broj;
    doktor md[200];
    scanf("%d", &n);

    for (i = 0; i < n; i++){
        //ime na doktor
        scanf("%s", &md[i].ime);
        //broj na pacienti
        scanf("%d", &md[i].br_pac);
        //cena na pregled
        scanf("%f", &md[i].cena);

        for (j = 0; j < md[i].br_pac; j++){
            scanf("%s", &md[i].niza[j].ime);
            scanf("%d", &md[i].niza[j].zdrastveno);
            scanf("%d", &md[i].niza[j].pregledi);
        }
    }
    najuspesen_doktor(md, n);

    return 0;
}
