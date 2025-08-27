#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

const int MAX = 10; // Max number of accounts

class Transaction {
public:
    string type;
    float amount;
    string date;

    void recordTransaction(string t, float amt, string d) {
        type = t;
        amount = amt;
        date = d;
    }

    void showTransaction() {
        cout << "Type: " << type << ", Amount: " << amount << ", Date: " << date << endl;
    }
};

class Account {
public:
    int accountNumber;
    float balance;
    Transaction transactions[10]; // Store last 10 transactions
    int transCount;

    Account() {
        accountNumber = 0;
        balance = 0;
        transCount = 0;
    }

    void createAccount(int accNo) {
        accountNumber = accNo;
        balance = 0;
        transCount = 0;
    }

    void deposit(float amount, string date) {
        balance += amount;
        if (transCount < 10)
            transactions[transCount++].recordTransaction("Deposit", amount, date);
        cout << "Deposited successfully.\n";
    }

    void withdraw(float amount, string date) {
        if (balance >= amount) {
            balance -= amount;
            if (transCount < 10)
                transactions[transCount++].recordTransaction("Withdraw", amount, date);
            cout << "Withdrawn successfully.\n";
        } else {
            cout << "Insufficient balance!\n";
        }
    }

    void transfer(Account &receiver, float amount, string date) {
        if (balance >= amount) {
            balance -= amount;
            receiver.balance += amount;
            if (transCount < 10)
                transactions[transCount++].recordTransaction("Transfer to " + to_string(receiver.accountNumber), amount, date);
            if (receiver.transCount < 10)
                receiver.transactions[receiver.transCount++].recordTransaction("Transfer from " + to_string(accountNumber), amount, date);
            cout << "Transferred successfully.\n";
        } else {
            cout << "Insufficient balance for transfer!\n";
        }
    }

    void showBalance() {
        cout << "Account No: " << accountNumber << ", Balance: " << balance << endl;
    }

    void showTransactions() {
        cout << "Recent Transactions:\n";
        for (int i = 0; i < transCount; i++) {
            transactions[i].showTransaction();
        }
    }
};

class Customer {
public:
    string name;
    int id;
    Account account;

    void createCustomer(string n, int i, int accNo) {
        name = n;
        id = i;
        account.createAccount(accNo);
    }

    void showCustomerInfo() {
        cout << "Customer ID: " << id << ", Name: " << name << endl;
        account.showBalance();
    }
};

// Database
Customer customers[MAX];
int customerCount = 0;

Customer* findCustomerByAccount(int accNo) {
    for (int i = 0; i < customerCount; i++) {
        if (customers[i].account.accountNumber == accNo)
            return &customers[i];
    }
    return NULL;
}

// Main Menu
int main() {
    int choice;
    do {
        cout << "\n====== BANKING SYSTEM ======\n";
        cout << "1. Create Customer Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Transfer\n";
        cout << "5. View Balance\n";
        cout << "6. View Transactions\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        int accNo, accTo;
        float amount;
        string name, date;
        Customer *cust, *receiver;

        switch (choice) {
        case 1:
            cout << "Enter name: ";
            cin >> name;
            cout << "Enter customer ID: ";
            cin >> accNo;
            customers[customerCount].createCustomer(name, accNo, accNo);
            customerCount++;
            cout << "Customer account created successfully.\n";
            break;

        case 2:
            cout << "Enter account number: ";
            cin >> accNo;
            cust = findCustomerByAccount(accNo);
            if (cust) {
                cout << "Enter amount to deposit: ";
                cin >> amount;
                cout << "Enter date: ";
                cin >> date;
                cust->account.deposit(amount, date);
            } else {
                cout << "Account not found.\n";
            }
            break;

        case 3:
            cout << "Enter account number: ";
            cin >> accNo;
            cust = findCustomerByAccount(accNo);
            if (cust) {
                cout << "Enter amount to withdraw: ";
                cin >> amount;
                cout << "Enter date: ";
                cin >> date;
                cust->account.withdraw(amount, date);
            } else {
                cout << "Account not found.\n";
            }
            break;

        case 4:
            cout << "Enter your account number: ";
            cin >> accNo;
            cout << "Enter receiver account number: ";
            cin >> accTo;
            cust = findCustomerByAccount(accNo);
            receiver = findCustomerByAccount(accTo);
            if (cust && receiver) {
                cout << "Enter amount to transfer: ";
                cin >> amount;
                cout << "Enter date: ";
                cin >> date;
                cust->account.transfer(receiver->account, amount, date);
            } else {
                cout << "One or both accounts not found.\n";
            }
            break;

        case 5:
            cout << "Enter account number: ";
            cin >> accNo;
            cust = findCustomerByAccount(accNo);
            if (cust) {
                cust->showCustomerInfo();
            } else {
                cout << "Account not found.\n";
            }
            break;

        case 6:
            cout << "Enter account number: ";
            cin >> accNo;
            cust = findCustomerByAccount(accNo);
            if (cust) {
                cust->account.showTransactions();
            } else {
                cout << "Account not found.\n";
            }
            break;

        case 7:
            cout << "Exiting... Goodbye!\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 7);

    return 0;
}
