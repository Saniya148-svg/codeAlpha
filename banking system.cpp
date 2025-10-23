#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <iomanip>
#include <limits>

using namespace std;

class Account;

class Transaction {
private:
    string type;
    double amount;
    string timestamp;
    string details;

    string getCurrentTime() {
        time_t now = time(0);
        char* dt = ctime(&now);
        return string(dt);
    }

public:
    Transaction(string type, double amount, string details = "")
        : type(type), amount(amount), details(details) {
        timestamp = getCurrentTime();
    }

    void display() const {
        cout << left << setw(15) << type
             << setw(10) << amount
             << setw(25) << timestamp
             << "Details: " << details << endl;
    }
};

class Customer {
private:
    string name;
    string email;
    int customerId;
    static int nextCustomerId;

public:
    Customer(string name, string email) : name(name), email(email) {
        customerId = ++nextCustomerId;
    }

    int getId() const {
        return customerId;
    }

    string getName() const {
        return name;
    }

    void display() const {
        cout << "Customer ID: " << customerId << ", Name: " << name << ", Email: " << email << endl;
    }
};

int Customer::nextCustomerId = 0;

class Account {
private:
    int accountNumber;
    double balance;
    Customer* customer;
    vector<Transaction> transactions;
    static int nextAccountNumber;

public:
    Account(Customer* cust) : customer(cust), balance(0.0) {
        accountNumber = ++nextAccountNumber;
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    double getBalance() const {
        return balance;
    }

    Customer* getCustomer() const {
        return customer;
    }

    void deposit(double amount) {
        if (amount <= 0) {
            cout << "Invalid deposit amount.\n";
            return;
        }
        balance += amount;
        transactions.emplace_back("Deposit", amount);
        cout << "Deposited: " << amount << " into Account #" << accountNumber << endl;
    }

    void withdraw(double amount) {
        if (amount <= 0 || amount > balance) {
            cout << "Invalid withdrawal amount.\n";
            return;
        }
        balance -= amount;
        transactions.emplace_back("Withdrawal", amount);
        cout << "Withdrew: " << amount << " from Account #" << accountNumber << endl;
    }

    void transfer(Account &toAccount, double amount) {
        if (amount <= 0 || amount > balance) {
            cout << "Transfer failed: Invalid amount.\n";
            return;
        }
        balance -= amount;
        toAccount.balance += amount;
        transactions.emplace_back("Transfer Out", amount, "To Account #" + to_string(toAccount.getAccountNumber()));
        toAccount.transactions.emplace_back("Transfer In", amount, "From Account #" + to_string(accountNumber));
        cout << "Transferred: " << amount << " from Account #" << accountNumber
             << " to Account #" << toAccount.getAccountNumber() << endl;
    }

    void displayInfo() const {
        cout << "Account Number: " << accountNumber << ", Balance: $" << balance << endl;
        customer->display();
    }

    void showTransactions(int count = 5) const {
        cout << "\nLast " << count << " Transactions for Account #" << accountNumber << ":\n";
        int size = transactions.size();
        for (int i = max(0, size - count); i < size; ++i) {
            transactions[i].display();
        }
        cout << endl;
    }
};

int Account::nextAccountNumber = 1000;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

Account* findAccountByNumber(vector<Account*>& accounts, int accountNumber) {
    for (auto acc : accounts) {
        if (acc->getAccountNumber() == accountNumber)
            return acc;
    }
    return nullptr;
}

int main() {
    vector<Customer*> customers;
    vector<Account*> accounts;

    int choice;

    do {
        cout << "\n====== BANKING SYSTEM MENU ======\n";
        cout << "1. Create Customer and Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Transfer Funds\n";
        cout << "5. View Account Info\n";
        cout << "6. View Transaction History\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        clearInput();

        if (choice == 1) {
            string name, email;
            cout << "Enter customer name: ";
            getline(cin, name);
            cout << "Enter customer email: ";
            getline(cin, email);
            Customer* cust = new Customer(name, email);
            customers.push_back(cust);

            Account* acc = new Account(cust);
            accounts.push_back(acc);

            cout << "Customer and Account created. Account Number: " << acc->getAccountNumber() << endl;

        } else if (choice == 2) {
            int accNum;
            double amount;
            cout << "Enter account number: ";
            cin >> accNum;
            Account* acc = findAccountByNumber(accounts, accNum);
            if (acc) {
                cout << "Enter deposit amount: ";
                cin >> amount;
                acc->deposit(amount);
            } else {
                cout << "Account not found.\n";
            }

        } else if (choice == 3) {
            int accNum;
            double amount;
            cout << "Enter account number: ";
            cin >> accNum;
            Account* acc = findAccountByNumber(accounts, accNum);
            if (acc) {
                cout << "Enter withdrawal amount: ";
                cin >> amount;
                acc->withdraw(amount);
            } else {
                cout << "Account not found.\n";
            }

        } else if (choice == 4) {
            int fromAccNum, toAccNum;
            double amount;
            cout << "Enter sender account number: ";
            cin >> fromAccNum;
            Account* from = findAccountByNumber(accounts, fromAccNum);

            cout << "Enter receiver account number: ";
            cin >> toAccNum;
            Account* to = findAccountByNumber(accounts, toAccNum);

            if (from && to) {
                cout << "Enter amount to transfer: ";
                cin >> amount;
                from->transfer(*to, amount);
            } else {
                cout << "Invalid account number(s).\n";
            }

        } else if (choice == 5) {
            int accNum;
            cout << "Enter account number: ";
            cin >> accNum;
            Account* acc = findAccountByNumber(accounts, accNum);
            if (acc) {
                acc->displayInfo();
            } else {
                cout << "Account not found.\n";
            }

        } else if (choice == 6) {
            int accNum;
            cout << "Enter account number: ";
            cin >> accNum;
            Account* acc = findAccountByNumber(accounts, accNum);
            if (acc) {
                acc->showTransactions();
            } else {
                cout << "Account not found.\n";
            }

        } else if (choice == 0) {
            cout << "Exiting...\n";
        } else {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    for (auto acc : accounts) delete acc;
    for (auto cust : customers) delete cust;

    return 0;
}