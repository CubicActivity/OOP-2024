#include <iostream>
#include <cstring>
using namespace std;

class List{
private:
    int * broevi;
    int brojNaBroevi;

    void copy_list(const List & other){
        this->brojNaBroevi=other.getBrojNaBroevi();
        broevi=new int[other.getBrojNaBroevi()];
        for(int i=0;i<other.getBrojNaBroevi();i++){
            broevi[i]=other.getBroevi()[i];
        }
    }

public:

    List(){
        this->brojNaBroevi=0;
        this->broevi= nullptr;
    }

    List(const int * brojki,const int broj){
        this->brojNaBroevi=broj;
        broevi=new int[broj];
        for(int i=0;i<broj;i++){
            broevi[i]=brojki[i];
        }

    }
    List(const List &other){
        copy_list(other);
    }
    ~List(){
        delete [] broevi;
    }

    const List &operator=(const List & other){
        if(this!=&other){
            brojNaBroevi=other.getBrojNaBroevi();
            delete []broevi;
            broevi=new int[brojNaBroevi];
            for(int i=0;i<brojNaBroevi;i++){
                broevi[i]=other.getBroevi()[i];
            }
        }return *this;
    }

    void pecati(){
        cout<<brojNaBroevi<<": ";
        for(int i=0;i<brojNaBroevi;i++){
            cout<<broevi[i]<<" ";
        }cout<<"sum: "<<this->sum()<<" average: "<<this->average()<<endl;
    };

    int sum(){
        int sum=0;
        for(int i=0;i<brojNaBroevi;i++){
            sum+=broevi[i];
        }
        return sum;
    }
    double average(){
        return (double)sum()/brojNaBroevi;
    }


    int *getBroevi() const {
        return broevi;
    }

    int getBrojNaBroevi() const {
        return brojNaBroevi;
    }

};

class ListContainer{
private:
    List *listi;
    int brojNaListi;
    int brojNaObidiZaDodavanjeLista;
public:
    ListContainer(){
        listi=nullptr;
        brojNaListi=0;
        brojNaObidiZaDodavanjeLista=0;
    }

    ListContainer(const ListContainer &other){
        brojNaListi=other.getBrojNaListi();
        listi= new List[brojNaListi];
        for(int i=0;i<brojNaListi;i++){
            listi[i]=other.getListi()[i];
        }
        brojNaObidiZaDodavanjeLista=other.getBrojNaObidiZaDodavanjeLista();
    }

    ~ListContainer(){
        delete [] listi;
    }

    ListContainer& operator=(const ListContainer &other){
        if(this!=&other){
            this->brojNaListi=other.brojNaListi;

            delete [] listi;
            listi=new List[brojNaListi];

            for(int i=0;i<brojNaListi;i++){
                listi[i]=other.getListi()[i];
            }
            this->brojNaObidiZaDodavanjeLista=other.getBrojNaObidiZaDodavanjeLista();
        }return *this;
    }

    void print(){
        if(brojNaListi>0){
        for(int i=0;i<brojNaListi;i++){
            cout<<"List number: "<<i+1<<" List info: ";
            listi[i].pecati();
            
        }
            cout<<"Sum: "<<sum()<<" Average: "<<average()<<endl;
            cout<<"Successful attempts: "<<brojNaListi<<" Failed attempts: "<<brojNaObidiZaDodavanjeLista-brojNaListi<<endl;
        }
        else{
            cout<<"The list is empty"<<endl;
        }

    }

    void addNewList(List l){
        brojNaObidiZaDodavanjeLista++;
        bool found=false;
        for(int i=0;i<brojNaListi;i++){
            if(listi[i].sum()==l.sum()){
                found=true;
                break;
            }
        }

        if(!found){
            List *temp = new List[brojNaListi+1];
            for(int i=0;i<brojNaListi;i++){
                temp[i]=*new List(listi[i]);
            }
            temp[brojNaListi]=l;
            brojNaListi++;
            delete [] listi;
            //listi = new List[brojNaListi+1];
            listi = temp;


            //delete [] temp;

        }
    }

    int sum(){
        int totalsum=0;
        for(int i=0;i<brojNaListi;i++){
            totalsum+=listi[i].sum();
        }
        return totalsum;
    }

    double average(){
        int count=0;
        for(int i=0;i<brojNaListi;i++){
            count+=listi[i].getBrojNaBroevi();
        }
        return (double)sum()/count;
    }

    List *getListi() const {
        return listi;
    }

    int getBrojNaListi() const {
        return brojNaListi;
    }

    int getBrojNaObidiZaDodavanjeLista() const {
        return brojNaObidiZaDodavanjeLista;
    }



};



//////////////////////////write code here

int main() {

    ListContainer lc;
    int N;
    cin>>N;

    for (int i=0;i<N;i++) {
        int n;
        int niza[100];

        cin>>n;

        for (int j=0;j<n;j++){
            cin>>niza[j];

        }

        List l=List(niza,n);
        lc.addNewList(l);
    }


    int testCase;
    cin>>testCase;

    if (testCase==1) {
        cout<<"Test case for operator ="<<endl;
        ListContainer lc1;
        lc1.print();
        cout<<lc1.sum()<<" "<<lc.sum()<<endl;
        lc1=lc;
        lc1.print();
        cout<<lc1.sum()<<" "<<lc.sum()<<endl;
        lc1.sum();
        lc1.average();

    }
    else {
        lc.print();
    }
}