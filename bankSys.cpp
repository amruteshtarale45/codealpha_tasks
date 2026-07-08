#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Transaction class
class Transaction {
public:
    string type;      // Deposit, Withdraw, Transfer
    float amount;
    string details;   // Extra info (e.g., "Transferred to Alice")

    Transaction(string t, float a, string d) {
        type = t;
        amount = a;
        details = d;
    }

    void display() {
        cout << type << " of " << amount << " | " << details << endl;
    }
};

// Account class
class Account {
private:
    string customerName;
    float balance;
    vector<Transaction> history;

public:
    Account(string name, float initialBalance) {
        customerName = name;
        balance = initialBalance;
    }

    string getName() { return customerName; }
    float getBalance() { return balance; }

    void deposit(float amount) {
        balance += amount;
        history.push_back(Transaction("Deposit", amount, "Amount deposited"));
        cout << "Deposit successful! New balance = " << balance << endl;
    }

    void withdraw(float amount) {
        if (balance >= amount) {
            balance -= amount;
            history.push_back(Transaction("Withdraw", amount, "Amount withdrawn"));
            cout << "Withdrawal successful! New balance = " << balance << endl;
        } else {
            cout << "Insufficient balance!\n";
        }
    }

    void transfer(Account &receiver, float amount) {
        if (balance >= amount) {
            balance -= amount;
            receiver.balance += amount;
            history.push_back(Transaction("Transfer", amount, "Sent to " + receiver.getName()));
            receiver.history.push_back(Transaction("Transfer", amount, "Received from " + customerName));
            cout << "Transfer successful! New balance = " << balance << endl;
        } else {
            cout << "Insufficient balance for transfer!\n";
        }
    }

    void showTransactions() {
        cout << "--- Transaction History for " << customerName << " ---\n";
        for (auto &t : history) {
            t.display();
        }
    }

    void showInfo() {
        cout << "Customer: " << customerName << " | Balance: " << balance << endl;
        showTransactions();
    }
};

// Banking System
class Bank {
private:
    vector<Account> accounts;

public:
    void createAccount(string name, float initialBalance) {
        accounts.push_back(Account(name, initialBalance));
        cout << "Account created successfully for " << name << "!\n";
    }

    Account* findAccount(string name) {
        for (auto &acc : accounts) {
            if (acc.getName() == name) return &acc;
        }
        return nullptr;
    }

    void menu() {
        int choice;
        do {
            cout << "\n--- Banking Menu ---\n";
            cout << "1. Create Account\n2. Deposit\n3. Withdraw\n4. Transfer\n5. Show Account Info\n6. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            if (choice == 1) {
                string name;
                float balance;
                cout << "Enter customer name: ";
                cin >> name;
                cout << "Enter initial balance: ";
                cin >> balance;
                createAccount(name, balance);
            }
            else if (choice == 2) {
                string name; float amount;
                cout << "Enter customer name: ";
                cin >> name;
                cout << "Enter deposit amount: ";
                cin >> amount;
                Account* acc = findAccount(name);
                if (acc) acc->deposit(amount);
                else cout << "Account not found!\n";
            }
            else if (choice == 3) {
                string name; float amount;
                cout << "Enter customer name: ";
                cin >> name;
                cout << "Enter withdrawal amount: ";
                cin >> amount;
                Account* acc = findAccount(name);
                if (acc) acc->withdraw(amount);
                else cout << "Account not found!\n";
            }
            else if (choice == 4) {
                string sender, receiver; float amount;
                cout << "Enter sender name: ";
                cin >> sender;
                cout << "Enter receiver name: ";
                cin >> receiver;
                cout << "Enter transfer amount: ";
                cin >> amount;
                Account* accSender = findAccount(sender);
                Account* accReceiver = findAccount(receiver);
                if (accSender && accReceiver) accSender->transfer(*accReceiver, amount);
                else cout << "Sender or receiver account not found!\n";
            }
            else if (choice == 5) {
                string name;
                cout << "Enter customer name: ";
                cin >> name;
                Account* acc = findAccount(name);
                if (acc) acc->showInfo();
                else cout << "Account not found!\n";
            }
            else if (choice == 6) {
                cout << "Exiting program...\n";
            }
            else {
                cout << "Invalid choice!\n";
            }

        } while (choice != 6);
    }
};

int main() {
    Bank bank;
    bank.menu();
    return 0;
}
