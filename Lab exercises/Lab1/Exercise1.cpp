#include <iostream>

using namespace std;

struct Transaction{
    int id, platenaSuma,provizija;
    int kreditna;

};


int main()
{

    int n;
    cin>>n;
    Transaction transakcii[n];
    bool notfound=true;

    for(int i=0;i<n;i++){
        cin>>transakcii[i].id>>transakcii[i].platenaSuma>>transakcii[i].provizija>>transakcii[i].kreditna;
        if(transakcii[i].kreditna==1){
            notfound=false;
            cout<<transakcii[i].id<<" "<<transakcii[i].platenaSuma+transakcii[i].provizija<<endl;
        }
    }
    if(notfound)cout<<"No credit card transaction"<<endl;

    return 0;
}
