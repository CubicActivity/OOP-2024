#include <iostream>
#include <cstring>
using namespace std;

// TODO: Implement 'Achievement' and 'UserProfile' classes
class UserProfile;  // Forward declaration of UserProfile

class Achievement {
private:
    char name[100];
    char description[100];
    static int totalUserAchievements;

public:
    Achievement() {
        strcpy(name, "");
        strcpy(description, "");
    }

    Achievement(const char* name, const char* description) {
        strcpy(this->name, name);
        strcpy(this->description, description);
    }

    Achievement(const Achievement& other) {
        strcpy(name, other.name);
        strcpy(description, other.description);
    }

    void print() {
        cout << name << endl << description << endl;
    }

    static void incrementTotalUserAchievements() {
        totalUserAchievements++;
    }

    friend class UserProfile;
    friend void showAchievementsProgress(UserProfile profiles[], int n, Achievement achievements[], int m);
};

int Achievement::totalUserAchievements = 0;

class UserProfile {
private:
    char name[100];
    Achievement achievements[50];
    int n;

public:
    UserProfile() {
        strcpy(name, "");
        n = 0;
    }

    UserProfile(const char* name) {
        strcpy(this->name, name);
        n = 0;
    }

    void print() {
        cout <<"User: "<< name << endl;
        cout<<"Achievements: "<<endl;
        for (int i = 0; i < n; i++) {
            achievements[i].print();
        }
    }

    void addAchievement(const Achievement& achievement) {
        achievements[n++] = achievement;
        Achievement::incrementTotalUserAchievements();
    }

    friend void showAchievementsProgress(UserProfile profiles[], int n, Achievement achievements[], int m);
};

void showAchievementsProgress(UserProfile profiles[], int n, Achievement achievements[], int m) {
    for (int i = 0; i < m; i++) {
        achievements[i].print();
        int userCount = 0;
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < profiles[j].n; k++) {
                if (strcmp(achievements[i].name, profiles[j].achievements[k].name) == 0) {
                    userCount++;
                }
            }
        }
        cout << "---Percentage of users who have this achievement: " << (double)userCount / n * 100 << "%" << endl;
    }
    cout << "------Average completion rate of the game: " << (double)Achievement::totalUserAchievements / (n * m) * 100 << "%" << endl;
}



// Don't modify
int main() {
    char testcase[100];
    cin.getline(testcase, 100);

    int n;
    cin >> n;
    cin.ignore();

    char ignore[100];
    cin.getline(ignore, 100);
    UserProfile users[100];
    for (int i = 0; i < n; ++i) {
        char name[100];
        cin >> name;
        users[i] = UserProfile(name);
    }

    int m;
    cin >> m;
    cin.ignore();

    cin.getline(ignore, 100);
    Achievement achievements[100];
    for (int i = 0; i < m; ++i) {
        char name[100], description[100];
        cin.getline(name, 100);
        cin.getline(description, 100);
        achievements[i] = Achievement(name, description);
    }

    int k;
    cin >> k;
    cin.ignore();

    cin.getline(ignore, 100);
    for (int i = 0; i < k; ++i) {
        int numUser, numAchievement;
        cin >> numUser >> numAchievement;
        numUser -= 1;
        numAchievement -= 1;
        users[numUser].addAchievement(achievements[numAchievement]);
    }

    if (testcase[8] == 'A') {  // Testing Achievement methods.
         for (int i = 0; i < m; ++i) {
             achievements[i].print();
         }
         Achievement::incrementTotalUserAchievements();
    } else if (testcase[8] == 'U') {  // Testing UserProfile methods.
        for (int i = 0; i < n; ++i) {
            users[i].print();
        }
    } else {  // Testing showAchievementsProgress function.
        showAchievementsProgress(users, n, achievements, m);
    }

    return 0;
}