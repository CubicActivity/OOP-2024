#include <iostream>
#include <cstring>
#include <fstream>
using namespace std;


class Student{
private:
    string index;
    string ime;
    string prezime;
    int poeni;
public:
    Student(){
        poeni=0;
    }
    Student(string ind, string name, string surname, int points){
        index=ind;
        ime=name;
        prezime=surname;
        poeni=points;
    }
    int grade(){
        if(poeni<50)return 5;
        else if(poeni<60)return 6;
        else if(poeni<70)return 7;
        else if(poeni<80)return 8;
        else if(poeni<90)return 9;
        else return 10;
    }
    friend ostream &operator <<(ostream &os, Student &other){
        os<<other.index<<" "<<other.ime<<" "<<other.prezime<<" "<<other.poeni<<" Grade: "<<other.grade()<<endl;
        return os;
    }

    const string &getIndex() const {
        return index;
    }

    const string &getIme() const {
        return ime;
    }

    const string &getPrezime() const {
        return prezime;
    }

    int getPoeni() const {
        return poeni;
    }
};

class StudentFailedException{
public:
    void print(string index){
        cout<<"Student with id "<<index<<" failed the course"<<endl;
    }
};

class Results{
private:
    Student *s;
    int numberOfStudents;
public:
    Results(){
        s= new Student[0];
        numberOfStudents=0;
    }

    Results &operator +=(Student &novStudent){
        try{
            if(novStudent.getPoeni()<50){
                throw StudentFailedException();
            }else{
                Student *nova= new Student[numberOfStudents+1];
                for(int i=0;i<numberOfStudents;i++){
                    nova[i]=s[i];
                }
                nova[numberOfStudents]=novStudent;
                numberOfStudents++;
                delete [] s;
                s=nova;
            }
        }catch (StudentFailedException e){
            e.print(novStudent.getIndex());
        }

        return *this;
    }

    friend ostream &operator <<(ostream &os, Results &other){
        for(int i=0;i<other.numberOfStudents;i++){
            cout<<other.s[i];
        }
        return os;
    }

    Results withGrade(int grade){
        Results res;
        for(int i=0;i<numberOfStudents;i++){
            if(s[i].grade()==grade){
                res+=s[i];
            }
        }
        return  res;
    }

    Student *getS() const {
        return s;
    }

    int getNumberOfStudents() const {
        return numberOfStudents;
    }
};

void wtf() {
    ofstream fout("input.txt");
    string line;
    while (getline(std::cin, line)) {
        if (line == "----"){
            break;
        }
        string substring="";
        for(int i=0;i<line.size();i++){
            if(line[i]!=' '){
                substring+=line[i];
            }else{
                fout<<substring<<endl;
                substring="";
            }
            if(i==line.size()-1){
                fout<<substring<<endl;
            }
        }
    }
}

void rff(string path) {
    ifstream fin(path);
    string line;
    bool found=false;
    while (getline(fin, line)) {
        cout << line << endl;
        found=true;
    }
    if(!found)cout<<"None"<<endl;

}


int main() {

    wtf();

    Results results;
    //TODO your code here
    //TODO Read the students from the file and add them in `results`
    string index,ime,prezime;
    int poeni;
    ifstream input1("input.txt");
    while(getline(input1,index)){
        getline(input1,ime);
        getline(input1,prezime);
        input1>>poeni;
        input1.ignore();

        Student s(index,ime,prezime,poeni);
        results+=s;
    }


    //DO NOT MODIFY THE CODE BETWEEN THIS AND THE NEXT COMMENT
    int grade;
    cin >> grade;
    //DO NOT MODIFY THE CODE BETWEEN THIS AND THE PREVIOUS COMMENT

    //TODO Save the results in the files output1.txt and output2.txt after this line

    ofstream output1("output1.txt");
    for(int i=0;i< results.getNumberOfStudents();i++){
        output1<<results.getS()[i];
    }
    output1.close();


    ofstream output2("output2.txt");
    results= results.withGrade(grade);
    for(int i=0;i< results.getNumberOfStudents();i++){
        output2<<results.getS()[i];
    }
    output2.close();

    //DO NOT MODIFY THE CODE BELLOW

    cout << "All students:" << endl;
    rff("output1.txt");
    cout << "Grade report for grade " << grade << ": " << endl;
    rff("output2.txt");


    return 0;
}