#include <iostream>
#include <cstdlib>
#include <cstring>

using namespace std;

class Image{
protected:
    char *name;
    char user[50];
    int width,height;

public:

    Image(char * ime="untitled", char * username="unknown",int wid=800,int hei=800){
        name= new char[strlen(ime)+1];
        strcpy(name,ime);
        strcpy(user,username);
        width=wid;
        height=hei;
    }


    friend ostream &operator<<(ostream &os, Image &other){
        cout<<other.name<<" "<<other.user<<" "<<other.fileSize()<<endl;
        return os;
    }
    virtual bool operator>(Image &other)const{
        return fileSize()>other.fileSize();
    }

    virtual int fileSize()const{
        return width*height*3;
    }

    char *getName() const {
        return name;
    }

    const char *getUser() const {
        return user;
    }

    int getWidth() const {
        return width;
    }

    int getHeight() const {
        return height;
    }
};

class TransparentImage:public Image{
protected:
    bool transparent;
public:
    TransparentImage(char * ime="untitled", char * username="unknown",int wid=800,int hei=800, bool trans= true): Image(ime,username,wid,hei){
        transparent=trans;
    }
    int fileSize()const override{
        if(transparent)
        return width*height*4;
        else return width*height+((width*height)/8);
    }


    bool operator>(Image &other)const override{
        return fileSize()>other.fileSize();
    }
    friend ostream &operator<<(ostream &os, TransparentImage &other){
        cout<<other.name<<" "<<other.user<<" "<<other.fileSize()<<endl;
        return os;
    }
};

class Folder {
protected:
    char name[255];
    char owner[50];
    Image *images[100];
    int numberOfImages;
public:
    Folder() {

    }

    Folder(char *name, char *user_name = "unknown") {
        strcpy(this->name, name);
        strcpy(owner, user_name);
        numberOfImages = 0;
    }

    int folderSize() const {
        int sum = 0;
        for (int i=0;i<numberOfImages;i++) {
            sum += images[i]->fileSize();
        }
        return sum;
    }

    Folder &operator+=(Image &image) {
        images[numberOfImages] = &image;
        numberOfImages++;
        return *this;
    }

    Folder &operator+=(TransparentImage &image) {
        images[numberOfImages] = &image;
        numberOfImages++;
        return *this;
    }

    friend ostream &operator<<(ostream &os, Folder &other) {
        cout << other.name << " " << other.owner << endl;
        cout<<"--"<<endl;
        for (int i = 0; i < other.numberOfImages; i++) {
            if (i != other.numberOfImages - 1)
                cout << other.images[i]->getName() << " " << other.images[i]->getUser() << " "
                     << other.images[i]->fileSize() << endl;
            else {
                cout<< other.images[i]->getName() << " " << other.images[i]->getUser() << " "
                     << other.images[i]->fileSize() <<endl;

            }


        }cout<< "--"<<endl<<"Folder size: " << other.folderSize() << endl;
        return os;
    }

    Image *operator[](int index) {
        if (images[index])return images[index];
        else return nullptr;
    }

    Image *getMaxFile() {
        int max = images[0]->fileSize();
        int index = 0;
        for (int i = 0; i < numberOfImages; i++) {
            if (images[i]->fileSize() > max) {
                max = images[i]->fileSize();
                index = i;
            }
        }
        return images[index];

    }

      char *getName() {
        return name;
    }

    const char *getOwner() const {
        return owner;
    }

    Image *const *getImages() const {
        return images;
    }

    int getNumberOfImages() const {
        return numberOfImages;
    }

};
Folder& max_folder_size(Folder *folders, int n) {
    int max = folders[0].folderSize();
    int index = 0;
    for (int i = 0; i < n; i++) {
        if (folders[i].folderSize() > max) {
            max = folders[i].folderSize();
            index = i;
        }
    }
    return folders[index];
}
// TODO...

    int main() {

        int tc; // Test Case

        char name[255];
        char user_name[51];
        int w, h;
        bool tl;

        cin >> tc;

        if (tc == 1) {
            // Testing constructor(s) & operator << for class File

            cin >> name;
            cin >> user_name;
            cin >> w;
            cin >> h;


            Image f1;

            cout << f1;

            Image f2(name);
            cout << f2;

            Image f3(name, user_name);
            cout << f3;

            Image f4(name, user_name, w, h);
            cout << f4;
        } else if (tc == 2) {
            // Testing constructor(s) & operator << for class TextFile
            cin >> name;
            cin >> user_name;
            cin >> w >> h;
            cin >> tl;

            TransparentImage tf1;
            cout << tf1;

            TransparentImage tf4(name, user_name, w, h, tl);
            cout << tf4;
        } else if (tc == 3) {
            // Testing constructor(s) & operator << for class Folder
            cin >> name;
            cin >> user_name;

            Folder f3(name, user_name);
            cout << f3;
        } else if (tc == 4) {
            // Adding files to folder
            cin >> name;
            cin >> user_name;

            Folder dir(name, user_name);

            Image *f;
            TransparentImage *tf;

            int sub, fileType;

            while (1) {
                cin >> sub; // Should we add subfiles to this folder
                if (!sub) break;

                cin >> fileType;
                if (fileType == 1) { // Reading File
                    cin >> name;
                    cin >> user_name;
                    cin >> w >> h;
                    f = new Image(name, user_name, w, h);
                    dir += *f;
                } else if (fileType == 2) {
                    cin >> name;
                    cin >> user_name;
                    cin >> w >> h;
                    cin >> tl;
                    tf = new TransparentImage(name, user_name, w, h, tl);
                    dir += *tf;
                }
            }
            cout << dir;
        } else if (tc == 5) {
            // Testing getMaxFile for folder

            cin >> name;
            cin >> user_name;

            Folder dir(name, user_name);

            Image *f;
            TransparentImage *tf;

            int sub, fileType;

            while (1) {
                cin >> sub; // Should we add subfiles to this folder
                if (!sub) break;

                cin >> fileType;
                if (fileType == 1) { // Reading File
                    cin >> name;
                    cin >> user_name;
                    cin >> w >> h;
                    f = new Image(name, user_name, w, h);
                    dir += *f;
                } else if (fileType == 2) {
                    cin >> name;
                    cin >> user_name;
                    cin >> w >> h;
                    cin >> tl;
                    tf = new TransparentImage(name, user_name, w, h, tl);
                    dir += *tf;
                }
            }
            cout << *(dir.getMaxFile());
        } else if (tc == 6) {
            // Testing operator [] for folder

            cin >> name;
            cin >> user_name;

            Folder dir(name, user_name);

            Image *f;
            TransparentImage *tf;

            int sub, fileType;

            while (1) {
                cin >> sub; // Should we add subfiles to this folder
                if (!sub) break;

                cin >> fileType;
                if (fileType == 1) { // Reading File
                    cin >> name;
                    cin >> user_name;
                    cin >> w >> h;
                    f = new Image(name, user_name, w, h);
                    dir += *f;
                } else if (fileType == 2) {
                    cin >> name;
                    cin >> user_name;
                    cin >> w >> h;
                    cin >> tl;
                    tf = new TransparentImage(name, user_name, w, h, tl);
                    dir += *tf;
                }
            }

            cin >> sub; // Reading index of specific file
            cout << *dir[sub];
        } else if (tc == 7) {
            // Testing function max_folder_size
            int folders_num;

            Folder dir_list[10];

            Folder dir;
            cin >> folders_num;

            for (int i = 0; i < folders_num; ++i) {
                cin >> name;
                cin >> user_name;
                dir = Folder(name, user_name);


                Image *f;
                TransparentImage *tf;

                int sub, fileType;

                while (1) {
                    cin >> sub; // Should we add subfiles to this folder
                    if (!sub) break;

                    cin >> fileType;
                    if (fileType == 1) { // Reading File
                        cin >> name;
                        cin >> user_name;
                        cin >> w >> h;
                        f = new Image(name, user_name, w, h);
                        dir += *f;
                    } else if (fileType == 2) {
                        cin >> name;
                        cin >> user_name;
                        cin >> w >> h;
                        cin >> tl;
                        tf = new TransparentImage(name, user_name, w, h, tl);
                        dir += *tf;
                    }
                }
                dir_list[i] = dir;
            }
            cout << max_folder_size(dir_list, folders_num);
        }
        return 0;

}