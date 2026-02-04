#include <iostream>
#include <cstring>
#define NEDELI 4
#define DENOVI 5
using namespace std;
// ovde strukturata RabotnaNedela

typedef struct RabotnaNedela{
    int casovi[5];
    int brojNedela;
} RN;

// ovde strukturata Rabotnik

typedef struct Rabotnik{
    char ime[50];
    RabotnaNedela nedeli[4];
}R;

// ovde funkciite

int maxNedela(Rabotnik *r){
    int maxrabotniCasovi=0;
    int brojNaNedela;
    for(int i=0;i<4;i++){
        int rabotniCasovi=0;
        for(int j=0;j<5;j++){
            rabotniCasovi+=r->nedeli[i].casovi[j];
        }
        if(rabotniCasovi>maxrabotniCasovi){
            maxrabotniCasovi=rabotniCasovi;
            brojNaNedela=i;
        }
    }
    return brojNaNedela+1;
}

void table(Rabotnik *r, int n){
    cout << "Rab\t" << "1\t" << "2\t" << "3\t" << "4\t" << "Vkupno" << endl;
    for(int l=0;l<n;l++){
        cout<<r[l].ime<<"\t";
        int vkupno=0;
        for(int i=0;i<4;i++){
            int rabotniCasovi=0;
            for(int j=0;j<5;j++){
                rabotniCasovi+=r[l].nedeli[i].casovi[j];
            }
            vkupno+=rabotniCasovi;
            cout<<rabotniCasovi<<"\t";
        }
        cout<<vkupno<<endl;

    }
}

int main() {
    int n;
    scanf("%d", &n);
    R rabotnici[n];
    int i;
    for (i = 0; i < n; ++i) {
        scanf("%s", rabotnici[i].ime);
        int j;
        for (j = 0; j < NEDELI; ++j) {
            int k;
            for (k = 0; k < DENOVI; ++k) {
                scanf("%d", &rabotnici[i].nedeli[j].casovi[k]);
            }

        }
    }
    printf("TABLE\n");
    table(rabotnici, n);
    printf("MAX NEDELA NA RABOTNIK: %s\n", rabotnici[n / 2].ime);
    printf("%d\n", maxNedela(&rabotnici[n / 2]));
    return 0;
}
