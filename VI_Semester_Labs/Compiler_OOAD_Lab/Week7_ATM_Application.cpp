#include <iostream>
#include <string>
#include <map>
#include <iomanip>
using namespace std;

class Account {
private:
    string accountNumber;
    string pin;
    double balance;
    
public:
    Account(string accNo = "", string p = "", double bal = 0) 
        : accountNumber(accNo), pin(p), balance(bal) {}
    
    bool verifyPin(string p) {
        return pin == p;
    }
    
    double getBalance() {
        return balance;
    }
    
    bool withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient balance!\n";
            return false;
        }
        balance -= amount;
        return true;
    }
    
    void deposit(double amount) {
        balance += amount;
    }
    
    string getAccountNumber() {
        return accountNumber;
    }
};

class ATM {
private:
    map<string, Account> accounts;
    Account* currentAccount;
    
public:
    ATM() : currentAccount(nullptr) {
        // Initialize with sample accounts
        accounts["1001"] = Account("1001", "1234", 5000.0);
        accounts["1002"] = Account("1002", "5678", 10000.0);
        accounts["1003"] = Account("1003", "9999", 7500.0);
    }
    
    bool login(string accountNo, string pin) {
        if (accounts.find(accountNo) != accounts.end()) {
            if (accounts[accountNo].verifyPin(pin)) {
                currentAccount = &accounts[accountNo];
                return true;
            }
        }
        return false;
    }
    
    void logout() {
        currentAccount = nullptr;
    }
    
    void checkBalance() {
        if (currentAccount) {
            cout << "\nCurrent Balance: $" << fixed << setprecision(2) 
                 << currentAccount->getBalance() << endl;
        }
    }
    
    void withdrawMoney() {
        if (!currentAccount) return;
        
        double amount;
        cout << "\nEnter amount to withdraw: $";
        cin >> amount;
        
        if (amount <= 0) {
            cout << "Invalid amount!\n";
            return;
        }
        
        if (currentAccount->withdraw(amount)) {
            cout << "Withdrawal successful!\n";
            cout << "Remaining balance: $" << fixed << setprecision(2) 
                 << currentAccount->getBalance() << endl;
        }
    }
    
    void depositMoney() {
        if (!currentAccount) return;
        
        double amount;
        cout << "\nEnter amount to deposit: $";
        cin >> amount;
        
        if (amount <= 0) {
            cout << "Invalid amount!\n";
            return;
        }
        
        currentAccount->deposit(amount);
        cout << "Deposit successful!\n";
        cout << "New balance: $" << fixed << setprecision(2) 
             << currentAccount->getBalance() << endl;
    }
    
    bool isLoggedIn() {
        return currentAccount != nullptr;
    }
};

void displayMenu() {
    cout << "\n===== ATM Menu =====\n";
    cout << "1. Check Balance\n";
    cout << "2. Withdraw Money\n";
    cout << "3. Deposit Money\n";
    cout << "4. Logout\n";
    cout << "5. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    ATM atm;
    string accountNo, pin;
    int choice;
    
    cout << "===== Welcome to ATM System =====\n";
    cout << "\nSample Accounts:\n";
    cout << "Account: 1001, PIN: 1234, Balance: $5000\n";
    cout << "Account: 1002, PIN: 5678, Balance: $10000\n";
    cout << "Account: 1003, PIN: 9999, Balance: $7500\n";
    
    cout << "\nEnter Account Number: ";
    cin >> accountNo;
    cout << "Enter PIN: ";
    cin >> pin;
    
    if (!atm.login(accountNo, pin)) {
        cout << "\nInvalid account number or PIN!\n";
        return 1;
    }
    
    cout << "\nLogin successful!\n";
    
    while (true) {
        displayMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                atm.checkBalance();
                break;
            case 2:
                atm.withdrawMoney();
                break;
            case 3:
                atm.depositMoney();
                break;
            case 4:
                atm.logout();
                cout << "\nLogged out successfully!\n";
                return 0;
            case 5:
                cout << "\nThank you for using ATM!\n";
                return 0;
            default:
                cout << "\nInvalid choice!\n";
        }
    }
    
    return 0;
}

/*
Sample Output:
===== Welcome to ATM System =====

Sample Accounts:
Account: 1001, PIN: 1234, Balance: $5000
Account: 1002, PIN: 5678, Balance: $10000
Account: 1003, PIN: 9999, Balance: $7500

Enter Account Number: 1001
Enter PIN: 1234

Login successful!

===== ATM Menu =====
1. Check Balance
2. Withdraw Money
3. Deposit Money
4. Logout
5. Exit
Choose an option: 1

Current Balance: $5000.00

===== ATM Menu =====
1. Check Balance
2. Withdraw Money
3. Deposit Money
4. Logout
5. Exit
Choose an option: 2

Enter amount to withdraw: $1000
Withdrawal successful!
Remaining balance: $4000.00

===== ATM Menu =====
1. Check Balance
2. Withdraw Money
3. Deposit Money
4. Logout
5. Exit
Choose an option: 4

Logged out successfully!
*/
