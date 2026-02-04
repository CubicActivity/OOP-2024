#include <iostream>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

enum UserType { PHYSICAL, LEGAL };

class Account {
    static int id_counter;
    char user_name[30];
    int id;
    UserType user_type;
    double balance;

public:

    Account(){
    }

    Account(char* name, int type, double balance)
        : balance(balance) {
        strcpy(this->user_name,name);
        id = ++id_counter;
        user_type=static_cast<UserType>(type);
    }

    friend ostream& operator<<(ostream& os, const Account& acc) {
        os << acc.id << " - " << acc.user_name << " ";
        if (acc.user_type == PHYSICAL) {
            os << "person ";
        } else {
            os << "company ";
        }
        os << acc.balance << endl;
        return os;
    }

    Account& operator-=(double amount) {
        balance -= amount;
        return *this;
    }

    static int getIdCounter();

    static void setIdCounter(int idCounter);

    const char *getUserName() const;

    int getId() const;

    void setId(int id);

    UserType getUserType() const;

    void setUserType(UserType userType);

    double getBalance() const;

    void setBalance(double balance);

};

int Account::id_counter = 111110;

int Account::getIdCounter() {
    return id_counter;
}

void Account::setIdCounter(int idCounter) {
    id_counter = idCounter;
}

const char *Account::getUserName() const {
    return user_name;
}

int Account::getId() const {
    return id;
}

void Account::setId(int id) {
    Account::id = id;
}

UserType Account::getUserType() const {
    return user_type;
}

void Account::setUserType(UserType userType) {
    user_type = userType;
}

double Account::getBalance() const {
    return balance;
}

void Account::setBalance(double balance) {
    Account::balance = balance;
}

class Bank {
    string bank_name;
    vector<Account> accounts;

public:

    Bank(){

    }

    Bank(string name) : bank_name(name) {}

    friend ostream& operator<<(ostream& os, const Bank& bank) {
        os << bank.bank_name << endl;
        for (const auto& acc : bank.accounts) {
            os << acc;
        }
        return os;
    }

    Bank& operator+=(const Account& acc) {
        for (const auto& a : accounts) {
            if (a.getId() == acc.getId()) {
                return *this;
            }
        }
        accounts.push_back(acc);
        return *this;
    }

    bool operator<(const Bank& other) const {
        return accounts.size() < other.accounts.size();
    }

    void bankFee() {
        for (auto& acc : accounts) {
            if (acc.getUserType() == PHYSICAL) {
                acc -= acc.getBalance() * 0.008;
            } else {
                acc -= acc.getBalance() * 0.015;
            }
        }
    }

};

Bank leastLiquid(Bank* banks, int n) {
    return *min_element(banks, banks + n);
}

int main() {
//YOUR CODE HERE:
        int testCase;
        cin>>testCase;
        if(testCase==0)
        {
            cout<<"TESTING ACCOUNT CONSTRUCTOR"<<endl;
            Account account1("Paul",0,32000);
            Account account2("Globex",1,500000);
            Account account3("Anna",0,8700);
            cout<<"TEST PASSED"<<endl;
        }else if(testCase==1)
        {
            cout<<"TESTING ACCOUNT OPERATOR <<"<<endl;
            Account account1("Paul",0,32000);
            Account account2("Globex",1,500000);
            Account account3("Anna",0,8700);
            cout<<account1;
            cout<<account2;
            cout<<account3;
            cout<<"TEST PASSED"<<endl;
        } else if(testCase==2)
        {
            cout<<"TESTING ACCOUNT OPERATOR -="<<endl;
            Account account1("Paul",0,32000);
            Account account2("Globex Industries",1,500000);
            Account account3("Anna",0,8700);
            cout<<account1;
            cout<<account2;
            cout<<account3;
            account1-=350;
            account2-=20000;
            account3-=500;
            cout<<"===== DECREASE ====="<<endl;
            cout<<account1;
            cout<<account2;
            cout<<account3;
            cout<<"TEST PASSED"<<endl;
        }else if(testCase==3)
        {
            cout<<"TESTING BANK CONSTRUCTOR and <<"<<endl;
            Bank bank1("Capital One Bank");
            cout<<bank1;
            cout<<"TEST PASSED"<<endl;
        }else if(testCase==4)
        {
            cout<<"TESTING BANK OPERATOR += and <<"<<endl;
            Account account1("Paul",0,32000);
            Account account2("Globex Industries",1,500000);
            Account account3("Anna",0,8700);
            Bank bank1("Capital One Bank");
            bank1+=account1;
            bank1+=account2;
            bank1+=account3;
            cout<<bank1;
            cout<<"TEST PASSED"<<endl;
        }
        else if(testCase==5)
        {
            cout<<"TESTING BANK OPERATOR += and <<"<<endl;
            Account account1("Paul",0,32000);
            Account account2("Globex Industries",1,500000);
            Account account3("Anna",0,8700);
            Bank bank1("Capital One Bank");
            bank1+=account1;
            bank1+=account2;
            bank1+=account3;
            bank1+=account1;
            cout<<bank1;
            cout<<"TEST PASSED"<<endl;
        }
        else if(testCase==6)
        {
            cout<<"TESTING BANK COPY-CONSTRUCTOR and OPERATOR ="<<endl;
            Account account1("Paul",0,32000);
            Account account2("Globex Industries",1,500000);
            Account account3("Anna",0,8700);
            Account account4("Umbrella Corporation",1,300000);
            Account account5("Theo",0,15500);
            Bank bank1("Capital One Bank");
            bank1+=account1;
            bank1+=account2;
            bank1+=account3;
            Bank bank2(bank1);
            Bank bank4;
            {
                Bank bank3("First National Bank");
                bank3+=account4;
                bank3+=account5;
                bank4=bank3;
            }
            cout<<bank2;
            cout<<bank4;
            cout<<"TEST PASSED"<<endl;
        }else if(testCase==7)
        {
            cout<<"TESTING BANK OPERATOR < "<<endl;
            Account account1("Paul",0,32000);
            Account account2("Globex Industries",1,500000);
            Account account3("Anna",0,8700);
            Account account4("Umbrella Corporation",1,300000);
            Account account5("Theo",0,15500);
            Bank bank1("Capital One Bank");
            bank1+=account1;
            bank1+=account2;
            bank1+=account3;
            Bank bank3("First National Bank");
            bank3+=account4;
            bank3+=account5;
            if(bank1<bank3)
            {
                cout<<"TEST FAILED"<<endl;
            }
            else
            {
                cout<<"TEST PASSED"<<endl;
            }
        }else if(testCase==8)
        {
            cout<<"TESTING METHOD bankFee()"<<endl;
            char name[30],name1[30];
            int type, numberOfBanks, numberOfAccounts;
            float money;
            cin>>numberOfBanks;
            cin.ignore();
            Bank banks[10];
            for(int i=0;i<numberOfBanks;i++)
            {
                cin.getline(name,20);
                banks[i]=Bank(name);
                cin>>numberOfAccounts;
                cin.ignore();
                Account accounts[10];
                for(int j=0;j<numberOfAccounts;j++)
                {
                    cin >> name1 >> type >> money;
                    cin.ignore();
                    accounts[j]=Account(name1,type,money);
                    banks[i]+=accounts[j];
                }
            }
            for(int i=0;i<numberOfBanks;i++)
            {
                cout<<banks[i];
                cout<<"FEE-PAID"<<endl;
                banks[i].bankFee();
                cout<<banks[i];
            }
        }else if(testCase==9)
        {
            cout<<"TESTING METHOD leastLiquid()"<<endl;
            char name[30],name1[30];
            int type, numberOfBanks, numberOfAccounts;
            float money;
            cin>>numberOfBanks;
            cin.ignore();
            Bank banks[10];
            for(int i=0;i<numberOfBanks;i++)
            {
                cin.getline(name,20);
                banks[i]=Bank(name);
                cin>>numberOfAccounts;
                cin.ignore();
                Account accounts[10];
                for(int j=0;j<numberOfAccounts;j++)
                {
                    cin >> name1 >> type >> money;
                    cin.ignore();
                    accounts[j]=Account(name1,type,money);
                    banks[i]+=accounts[j];
                }
            }
            cout<<leastLiquid(banks,numberOfBanks);
        }
        return 0;
    }

