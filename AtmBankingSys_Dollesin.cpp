#include <iostream>
#include <fstream>
#include <string>
#include <map>
using namespace std;

struct Account {
    int id;
    string name;
    string pin;
    double balance;
};

class ATM {
private:
    map<string, Account> accounts;
    string filename;

public:
    ATM(const string &file) : filename(file) {
        loadAccounts();
    }

    void loadAccounts() {
        ifstream file(filename);
        if (!file) {
            cout << "Error opening file." << endl;
            return;
        }
        Account acc;
        while (file >> acc.id >> acc.name >> acc.pin >> acc.balance) {
            accounts[acc.name] = acc;
        }
        file.close();
    }

    void saveAccounts() {
        ofstream file(filename);
        for (auto &pair : accounts) {
            Account &acc = pair.second;
            file << acc.id << " " << acc.name << " " << acc.pin << " " << acc.balance << endl;
        }
        file.close();
    }

    string login() {
        string name, pin;
        cout << "Enter Account Name: ";
        cin >> name;
        cout << "Enter PIN: ";
        cin >> pin;

        auto it = accounts.find(name);
        if (it != accounts.end() && it->second.pin == pin) {
            cout << "Login successful!" << endl;
            return name;
        } else {
            cout << "Invalid login." << endl;
            return "";
        }
    }

    void menu(const string &user) {
        int choice;
        do {
            cout << "\n1. Check Balance\n2. Deposit\n3. Withdraw\n4. Change PIN\n5. Exit\n";
            cout << "Choose an option: ";
            cin >> choice;

            if (choice == 1) {
                cout << "Balance: " << accounts[user].balance << endl;
            } else if (choice == 2) {
                double amt;
                cout << "Deposit amount: ";
                cin >> amt;
                accounts[user].balance += amt;
            } else if (choice == 3) {
                double amt;
                cout << "Withdraw amount: ";
                cin >> amt;
                if (amt <= accounts[user].balance) {
                    accounts[user].balance -= amt;
                } else {
                    cout << "Insufficient funds." << endl;
                }
            } else if (choice == 4) {
                string newPin;
                cout << "Enter new PIN: ";
                cin >> newPin;
                accounts[user].pin = newPin;
            }
        } while (choice != 5);

        saveAccounts(); 
    }
};

int main() {
    ATM atm("accounts.txt");
    string user = atm.login();
    if (!user.empty()) {
        atm.menu(user);
    }
    return 0;
}
