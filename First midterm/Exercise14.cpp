#include<iostream>
#include<cstring>

using namespace std;

enum Extension{txt=1,pdf=0,exe=2};



class File{
private:
    char * filename;
    Extension fileExtension;
    char * fileowner;
    int size; // in megabytes

    void copy_file(const File & other){
        this->filename=new char[strlen(other.getFilename())+1];
        this->fileowner=new char[strlen(other.getFileowner())+1];
        strcpy(this->filename,other.filename);
        strcpy(this->fileowner,other.fileowner);
        this->fileExtension=other.fileExtension;
        this->size=other.size;
    }

public:
    File(){
        filename=new char[5];
        strcpy(filename,"file");
        fileExtension=txt;
        fileowner = new char[6];
        strcpy(fileowner,"owner");
        size=0;
    }
    File(char * file, char* owner, int siz, Extension extension){
        this->filename=new char[strlen(file)+1];
        this->fileowner=new char[strlen(owner)+1];
        strcpy(filename,file);
        strcpy(fileowner, owner);
        size=siz;
        fileExtension=extension;
    }
    File (const File &other){
        copy_file(other);
    }

    ~File(){
        delete [] filename;
        delete [] fileowner;
    }

    File &operator=(const File &other){
        if(this!=&other){
            delete [] filename;
            delete [] fileowner;
            copy_file(other);
        }return *this;
    }


    char *getFilename() const {
        return filename;
    }

    Extension getFileExtension() const {
        return fileExtension;
    }

    char *getFileowner() const {
        return fileowner;
    }

    int getSize() const {
        return size;
    }

    void print(){
        cout<<"File name: "<<filename<<"."<<GetExtensionName(this->fileExtension)<<"\nFile owner: "<<fileowner<<"\nFile size: "<<size<<endl;
    }
    bool equalsType(const File &other){
        return strcmp(filename,other.getFilename())==0 && strcmp(GetExtensionName(fileExtension),GetExtensionName(other.fileExtension))==0;
    }
    bool equals(const File & other){
        return strcmp(filename,other.getFilename())==0 && strcmp(GetExtensionName(fileExtension),GetExtensionName(other.fileExtension))==0 && strcmp(this->fileowner,other.getFileowner())==0;
    }
    const char* GetExtensionName(Extension ext){
        switch(ext){
            case txt: return "txt";
            case pdf: return "pdf";
            case exe: return "exe";
            default: return "Unknown";
        }
    }
};

class Folder{
private:
    char * name;
    int totalfiles;
    File *files;

public:
    Folder(const char * ime){
        name=new char[strlen(ime)+1];
        strcpy(name,ime);
        totalfiles=0;
        files= nullptr;

    }

    ~Folder(){

        delete[] files;
    }

    void print(){
    cout<<"Folder name: "<<name<<endl;
    for(int i=0;i<totalfiles;i++) {
        files[i].print();
    }
    }

    void remove(const File & file){
        int index=0;
        File *temp = new File[totalfiles-1];
        for(int i=0;i<totalfiles;i++){
            if(files[i].equals(file)){
            }else {
                temp[index]=files[i];
                index++;
            }
        }
        delete [] files;
        files = temp;
        totalfiles--;

    }

    void add(const File & file){

        File *temp = new File[totalfiles+1];

        if(files!=nullptr){
        for(int i=0;i<totalfiles;i++){
            temp[i]=files[i];
        }
            delete [] files;
        }
        temp[totalfiles]=file;
        totalfiles++;
        files = temp;

    }

    char *getName() const {
        return name;
    }

    File *getFiles() const {
        return files;
    }

};


///KLASITE SE GORE!

int main() {
    char fileName[20];
    char fileOwner[20];
    int ext;
    int fileSize;

    int testCase;
    cin >> testCase;
    if (testCase == 1) {
        cout << "======= FILE CONSTRUCTORS AND = OPERATOR =======" << endl;
        cin >> fileName;
        cin >> fileOwner;
        cin >> fileSize;
        cin >> ext;

        File created = File(fileName, fileOwner, fileSize, (Extension) ext);
        File copied = File(created);
        File assigned = created;

        cout << "======= CREATED =======" << endl;
        created.print();
        cout << endl;
        cout << "======= COPIED =======" << endl;
        copied.print();
        cout << endl;
        cout << "======= ASSIGNED =======" << endl;
        assigned.print();
    }
    else if (testCase == 2) {
        cout << "======= FILE EQUALS & EQUALS TYPE =======" << endl;
        cin >> fileName;
        cin >> fileOwner;
        cin >> fileSize;
        cin >> ext;

        File first(fileName, fileOwner, fileSize, (Extension) ext);
        first.print();

        cin >> fileName;
        cin >> fileOwner;
        cin >> fileSize;
        cin >> ext;

        File second(fileName, fileOwner, fileSize, (Extension) ext);
        second.print();

        cin >> fileName;
        cin >> fileOwner;
        cin >> fileSize;
        cin >> ext;

        File third(fileName, fileOwner, fileSize, (Extension) ext);
        third.print();

        bool equals = first.equals(second);
        cout << "FIRST EQUALS SECOND: ";
        if (equals)
            cout << "TRUE" << endl;
        else
            cout << "FALSE" << endl;

        equals = first.equals(third);
        cout << "FIRST EQUALS THIRD: ";
        if (equals)
            cout << "TRUE" << endl;
        else
            cout << "FALSE" << endl;

        bool equalsType = first.equalsType(second);
        cout << "FIRST EQUALS TYPE SECOND: ";
        if (equalsType)
            cout << "TRUE" << endl;
        else
            cout << "FALSE" << endl;

        equalsType = second.equals(third);
        cout << "SECOND EQUALS TYPE THIRD: ";
        if (equalsType)
            cout << "TRUE" << endl;
        else
            cout << "FALSE" << endl;

    }
    else if (testCase == 3) {
        cout << "======= FOLDER CONSTRUCTOR =======" << endl;
        cin >> fileName;
        Folder folder(fileName);
        folder.print();

    }
    else if (testCase == 4) {
        cout << "======= ADD FILE IN FOLDER =======" << endl;
        char name[20];
        cin >> name;
        Folder folder(name);

        int iter;
        cin >> iter;

        while (iter > 0) {
            cin >> fileName;
            cin >> fileOwner;
            cin >> fileSize;
            cin >> ext;

            File file(fileName, fileOwner, fileSize, (Extension) ext);

            folder.add(file);
            iter--;
        }
        folder.print();
    }
    else {
        cout << "======= REMOVE FILE FROM FOLDER =======" << endl;
        char name[20];
        cin >> name;
        Folder folder(name);

        int iter;
        cin >> iter;

        while (iter > 0) {
            cin >> fileName;
            cin >> fileOwner;
            cin >> fileSize;
            cin >> ext;

            File file(fileName, fileOwner, fileSize, (Extension) ext);
            folder.add(file);
            iter--;
        }
        cin >> fileName;
        cin >> fileOwner;
        cin >> fileSize;
        cin >> ext;

        File file(fileName, fileOwner, fileSize, (Extension) ext);
        folder.remove(file);
        folder.print();
    }
    return 0;
}