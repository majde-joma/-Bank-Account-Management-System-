#include <iostream>
#include <vector>
#include <string>
using namespace std;

// ===============================
// 🔹 Base Class: BankAccount
// ===============================
class BankAccount {
private:
    string accountHolder;
    int accountNumber;
    double balance;

public:
    BankAccount(string holder, int number, double initialDeposit)
        : accountHolder(holder), accountNumber(number), balance(initialDeposit) {
    }

    virtual void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposited: $" << amount << endl;
        }
        else {
            cout << "Deposit amount must be positive!" << endl;
        }
    }

    virtual void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "Withdrew: $" << amount << endl;
        }
        else if (amount > balance) {
            cout << "Insufficient funds!" << endl;
        }
        else {
            cout << "Withdrawal amount must be positive!" << endl;
        }
    }

    virtual void checkBalance() const {
        cout << "Account Holder: " << accountHolder
            << ", Account Number: " << accountNumber
            << ", Balance: $" << balance << endl;
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    double getBalance() const {
        return balance;
    }

    virtual ~BankAccount() {}
};

// ===============================
// 🔹 Derived Class: RegularAccount
// ===============================
class RegularAccount : public BankAccount {
public:
    RegularAccount(string holder, int number, double initialDeposit)
        : BankAccount(holder, number, initialDeposit) {
    }

    void withdraw(double amount) override {
        if (amount > 0 && amount <= getBalance() + 500) { // Overdraft limit $500
            BankAccount::withdraw(amount);
        }
        else if (amount > getBalance() + 500) {
            cout << "Insufficient funds including overdraft limit!" << endl;
        }
        else {
            cout << "Withdrawal amount must be positive!" << endl;
        }
    }
};

// ===============================
// 🔹 Derived Class: SavingsAccount
// ===============================
class SavingsAccount : public BankAccount {
private:
    double interestRate;

public:
    SavingsAccount(string holder, int number, double initialDeposit, double rate)
        : BankAccount(holder, number, initialDeposit), interestRate(rate) {
    }

    void applyInterest() {
        double interest = getBalance() * interestRate / 100;
        deposit(interest);
        cout << "Applied interest: $" << interest << endl;
    }
};

// ===============================
// 🔹 Class: Bank
// ===============================
class Bank {
private:
    vector<BankAccount*> accounts{}; // ✅ initialized safely

public:
    Bank() = default;

    ~Bank() {
        for (auto account : accounts) {
            delete account;
        }
    }

    void createRegularAccount(const string& holder, int number, double initialDeposit) {
        accounts.push_back(new RegularAccount(holder, number, initialDeposit));
        cout << "✅ Regular account created successfully.\n";
    }

    void createSavingsAccount(const string& holder, int number, double initialDeposit, double rate) {
        accounts.push_back(new SavingsAccount(holder, number, initialDeposit, rate));
        cout << "✅ Savings account created successfully.\n";
    }

    BankAccount* findAccount(int number) {
        for (auto account : accounts) {
            if (account->getAccountNumber() == number) {
                return account;
            }
        }
        return nullptr;
    }

    void displayAllAccounts() {
        cout << "\n===== All Accounts =====\n";
        for (auto account : accounts) {
            account->checkBalance();
        }
        cout << "=========================\n";
    }
};

// ===============================
// 🔹 Main Function
// ===============================
int main() {
    Bank bank;
    int choice;

    do {
        cout << "\n==== Bank Account Management System ====\n";
        cout << "1- Create Regular Account\n";
        cout << "2- Create Savings Account\n";
        cout << "3- Deposit Money\n";
        cout << "4- Withdraw Money\n";
        cout << "5- Check Balance\n";
        cout << "6- Apply Interest (Savings Only)\n";
        cout << "7- Display All Accounts\n";
        cout << "8- Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            string holder;
            int number;
            double initialDeposit;
            cout << "Enter account holder name: ";
            cin >> holder;
            cout << "Enter account number: ";
            cin >> number;
            cout << "Enter initial deposit amount: ";
            cin >> initialDeposit;
            bank.createRegularAccount(holder, number, initialDeposit);
            break;
        }

        case 2: {
            string holder;
            int number;
            double initialDeposit, rate;
            cout << "Enter account holder name: ";
            cin >> holder;
            cout << "Enter account number: ";
            cin >> number;
            cout << "Enter initial deposit amount: ";
            cin >> initialDeposit;
            cout << "Enter interest rate (%): ";
            cin >> rate;
            bank.createSavingsAccount(holder, number, initialDeposit, rate);
            break;
        }

        case 3: {
            int number;
            double amount;
            cout << "Enter account number: ";
            cin >> number;
            cout << "Enter deposit amount: ";
            cin >> amount;
            BankAccount* account = bank.findAccount(number);
            if (account) {
                account->deposit(amount);
            }
            else {
                cout << "❌ Account not found!\n";
            }
            break;
        }

        case 4: {
            int number;
            double amount;
            cout << "Enter account number: ";
            cin >> number;
            cout << "Enter withdrawal amount: ";
            cin >> amount;
            BankAccount* account = bank.findAccount(number);
            if (account) {
                account->withdraw(amount);
            }
            else {
                cout << "❌ Account not found!\n";
            }
            break;
        }

        case 5: {
            int number;
            cout << "Enter account number: ";
            cin >> number;
            BankAccount* account = bank.findAccount(number);
            if (account) {
                account->checkBalance();
            }
            else {
                cout << "❌ Account not found!\n";
            }
            break;
        }

        case 6: {
            int number;
            cout << "Enter account number: ";
            cin >> number;
            BankAccount* account = bank.findAccount(number);
            SavingsAccount* savings = dynamic_cast<SavingsAccount*>(account);
            if (savings) {
                savings->applyInterest();
            }
            else {
                cout << "❌ This is not a savings account!\n";
            }
            break;
        }

        case 7:
            bank.displayAllAccounts();
            break;

        case 8:
            cout << "👋 Exiting... Thank you for using the system!\n";
            break;

        default:
            cout << "⚠️ Invalid choice! Please try again.\n";
        }

    } while (choice != 8);

    return 0;
}
