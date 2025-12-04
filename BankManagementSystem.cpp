// Bank Management System with Auto-generated 6-digit Account Numbers and Transaction History
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <random>
#include <ctime>
using namespace std;

class BankAccount {
    int accountNumber;
    string name, father, addr, type;
    float balance;

public:
    BankAccount() : accountNumber(0), balance(0) {}

    void open_account(int accNo) {
        accountNumber = accNo;
        cin.ignore();
        cout << "\nEnter Your Full Name : ";
        getline(cin, name);

        cout << "Enter Your Father's Name : ";
        getline(cin, father);

        cout << "Enter Your Address : ";
        getline(cin, addr);

        cout << "Type of Account You Want to Open (saving/current): ";
        getline(cin, type);

        cout << "Enter Your First Deposit Amount : ";
        cin >> balance;

        cout << "\nYour Account is created successfully! Account No: " << accountNumber << endl;
        save_transaction("Account opened with initial deposit: " + to_string(balance));
    }

    void deposit_money() {
        float d;
        cout << "\nEnter amount you want to deposit : ";
        cin >> d;

        if (d <= 0) {
            cout << "Invalid deposit amount!" << endl;
            return;
        }

        balance += d;
        cout << "Deposit successful. Your Current Balance is : " << balance << endl;
        save_transaction("Deposited: " + to_string(d));
    }

    void withdraw_money() {
        float w;
        cout << "\nEnter amount you want to withdraw : ";
        cin >> w;

        if (w > balance) {
            cout << "Insufficient Balance! Withdrawal cancelled." << endl;
        } else if (w <= 0) {
            cout << "Invalid withdrawal amount!" << endl;
        } else {
            balance -= w;
            cout << "Withdrawal successful. Remaining Balance: " << balance << endl;
            save_transaction("Withdrew: " + to_string(w));
        }
    }

    void display_account() const {
        cout << "\n----- Account Details -----" << endl;
        cout << "Account Number : " << accountNumber << endl;
        cout << "Name           : " << name << endl;
        cout << "Father's Name  : " << father << endl;
        cout << "Address        : " << addr << endl;
        cout << "Account Type   : " << type << endl;
        cout << "Balance        : " << balance << endl;
    }

    int getAccountNumber() const { return accountNumber; }

    void save_transaction(const string& details) {
        ofstream file("transactions.txt", ios::app);
        file << "Account " << accountNumber << ": " << details << "\n";
        file.close();
    }
};

class Bank {
    vector<BankAccount> accounts;

    int generate_account_number() {
        static mt19937 rng(time(0));
        uniform_int_distribution<int> dist(100000, 999999);

        int accNo;
        bool unique;
        do {
            accNo = dist(rng);
            unique = true;
            for (auto& acc : accounts) {
                if (acc.getAccountNumber() == accNo) {
                    unique = false;
                    break;
                }
            }
        } while (!unique);

        return accNo;
    }

public:
    void open_new_account() {
        BankAccount acc;
        int accNo = generate_account_number();
        acc.open_account(accNo);
        accounts.push_back(acc);
    }

    BankAccount* find_account(int accNo) {
        for (auto& acc : accounts) {
            if (acc.getAccountNumber() == accNo)
                return &acc;
        }
        return nullptr;
    }

    void deposit_to_account() {
        int accNo;
        cout << "\nEnter Account Number: ";
        cin >> accNo;

        BankAccount* acc = find_account(accNo);
        if (acc)
            acc->deposit_money();
        else
            cout << "Account not found!" << endl;
    }

    void withdraw_from_account() {
        int accNo;
        cout << "\nEnter Account Number: ";
        cin >> accNo;

        BankAccount* acc = find_account(accNo);
        if (acc)
            acc->withdraw_money();
        else
            cout << "Account not found!" << endl;
    }

    void display_account_info() {
        int accNo;
        cout << "\nEnter Account Number: ";
        cin >> accNo;

        BankAccount* acc = find_account(accNo);
        if (acc)
            acc->display_account();
        else
            cout << "Account not found!" << endl;
    }

    void view_transaction_history() {
        int accNo;
        cout << "\nEnter Account Number: ";
        cin >> accNo;

        ifstream file("transactions.txt");
        if (!file) {
            cout << "No transaction history available!" << endl;
            return;
        }

        string line;
        bool found = false;
        cout << "\n----- Transaction History for Account " << accNo << " -----\n";
        while (getline(file, line)) {
            if (line.find("Account " + to_string(accNo) + ":") != string::npos) {
                cout << line << endl;
                found = true;
            }
        }

        if (!found)
            cout << "No transactions found for this account." << endl;

        file.close();
    }
};

int main() {
    Bank bank;
    int ch;
    char option;

    cout << "\n<<---------------------------------------------------------------------->>" << endl;
    cout << "<<-------------------- Softakers Bank Welcomes You --------------------->>" << endl;
    cout << "<<---------------------------------------------------------------------->>" << endl;

    do {
        cout << "\n1. Open Account" << endl;
        cout << "2. Deposit Money" << endl;
        cout << "3. Withdraw Money" << endl;
        cout << "4. Display Account" << endl;
        cout << "5. View Transaction History" << endl;
        cout << "6. Exit" << endl;

        cout << "\nEnter your choice: ";
        cin >> ch;

        switch (ch) {
            case 1: bank.open_new_account(); break;
            case 2: bank.deposit_to_account(); break;
            case 3: bank.withdraw_from_account(); break;
            case 4: bank.display_account_info(); break;
            case 5: bank.view_transaction_history(); break;
            case 6: exit(0);
            default: cout << "Invalid choice! Please try again." << endl;
        }

        cout << "\nDo you want to continue banking? (Y/N): ";
        cin >> option;

    } while (option == 'y' || option == 'Y');

    return 0;
} 