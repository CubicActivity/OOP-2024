#include <iostream>

using namespace std;

struct FootballPlayer{
    char name[50];
    int dres, golovi;
};

struct FootballTeam{
    char name[100];
    FootballPlayer igraci[11];
    int vkupnoGol=0;
    
    void input(){
        cin>>name;
        for(int i=0;i<11;i++){
            cin>>igraci[i].name>>igraci[i].dres>>igraci[i].golovi;
            vkupnoGol+=igraci[i].golovi;
        }
    }
};



void bestTeam(FootballTeam * teams, int n){
    //pechati timot so najmnogu dadeni golovi
    //ako ima dva isti istpecati go prviot vnesen
    int indexMaxGol=0;
    int maxGol=0;
    for(int i=0;i<n;i++){
        if(teams[i].vkupnoGol>maxGol){
            maxGol=teams[i].vkupnoGol;
            indexMaxGol=i;
        }
    }
    cout<<"Najdobar tim e: "<<teams[indexMaxGol].name<<endl;
}

int main()
{
    
    int n;
    cin>>n;
    FootballTeam timovi[n];
    for(int i=0;i<n;i++){
        timovi[i].input();
    }
    bestTeam(timovi,n);
    
    return 0;
}
