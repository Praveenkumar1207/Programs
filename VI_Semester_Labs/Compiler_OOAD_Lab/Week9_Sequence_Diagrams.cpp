#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Message logging for sequence
class SequenceLogger {
public:
    static void logMessage(string from, string to, string message) {
        cout << left << setw(20) << from << " --> " 
             << setw(20) << to << " : " << message << endl;
    }
    
    static void logReturn(string from, string to, string message) {
        cout << left << setw(20) << from << " <-- " 
             << setw(20) << to << " : " << message << endl;
    }
};

// ATM Card
class ATMCard {
private:
    string cardNumber;
    string pin;
    
public:
    ATMCard(string num, string p) : cardNumber(num), pin(p) {}
    
    bool validatePin(string inputPin) {
        SequenceLogger::logMessage("ATM", "ATMCard", "validatePin(" + inputPin + ")");
        bool valid = (pin == inputPin);
        SequenceLogger::logReturn("ATMCard", "ATM", valid ? "true" : "false");
        return valid;
    }
    
    string getCardNumber() { return cardNumber; }
};

// Bank Account
class BankAccount {
private:
    string accountNumber;
    double balance;
    
public:
    BankAccount(string accNum, double bal) : accountNumber(accNum), balance(bal) {}
    
    bool checkBalance(double amount) {
        SequenceLogger::logMessage("BankServer", "BankAccount", 
                                   "checkBalance(" + to_string(amount) + ")");
        bool sufficient = (balance >= amount);
        SequenceLogger::logReturn("BankAccount", "BankServer", 
                                  sufficient ? "sufficient" : "insufficient");
        return sufficient;
    }
    
    void debit(double amount) {
        SequenceLogger::logMessage("BankServer", "BankAccount", 
                                   "debit(" + to_string(amount) + ")");
        balance -= amount;
        SequenceLogger::logReturn("BankAccount", "BankServer", "success");
    }
    
    double getBalance() { return balance; }
};

// Bank Server
class BankServer {
private:
    BankAccount* account;
    
public:
    BankServer(BankAccount* acc) : account(acc) {}
    
    bool verifyAccount(string cardNumber) {
        SequenceLogger::logMessage("ATM", "BankServer", 
                                   "verifyAccount(" + cardNumber + ")");
        // Simulate verification
        bool verified = true;
        SequenceLogger::logReturn("BankServer", "ATM", 
                                  verified ? "verified" : "invalid");
        return verified;
    }
    
    bool processWithdrawal(double amount) {
        SequenceLogger::logMessage("ATM", "BankServer", 
                                   "processWithdrawal(" + to_string(amount) + ")");
        
        if (account->checkBalance(amount)) {
            account->debit(amount);
            SequenceLogger::logReturn("BankServer", "ATM", "success");
            return true;
        }
        
        SequenceLogger::logReturn("BankServer", "ATM", "insufficient funds");
        return false;
    }
};

// ATM Machine
class ATM {
private:
    ATMCard* currentCard;
    BankServer* bankServer;
    
public:
    ATM(BankServer* server) : bankServer(server), currentCard(nullptr) {}
    
    bool insertCard(ATMCard* card) {
        cout << "\n[SEQUENCE: ATM Withdrawal Process]\n";
        cout << string(70, '=') << endl;
        
        SequenceLogger::logMessage("Customer", "ATM", "insertCard()");
        currentCard = card;
        SequenceLogger::logReturn("ATM", "Customer", "cardAccepted");
        return true;
    }
    
    bool enterPin(string pin) {
        SequenceLogger::logMessage("Customer", "ATM", "enterPin(" + pin + ")");
        
        if (currentCard && currentCard->validatePin(pin)) {
            bool verified = bankServer->verifyAccount(currentCard->getCardNumber());
            if (verified) {
                SequenceLogger::logReturn("ATM", "Customer", "pinAccepted");
                return true;
            }
        }
        
        SequenceLogger::logReturn("ATM", "Customer", "pinRejected");
        return false;
    }
    
    bool withdraw(double amount) {
        SequenceLogger::logMessage("Customer", "ATM", 
                                   "selectWithdraw(" + to_string(amount) + ")");
        
        if (bankServer->processWithdrawal(amount)) {
            SequenceLogger::logMessage("ATM", "CashDispenser", 
                                       "dispenseCash(" + to_string(amount) + ")");
            SequenceLogger::logReturn("CashDispenser", "ATM", "cashDispensed");
            SequenceLogger::logReturn("ATM", "Customer", "transactionComplete");
            return true;
        }
        
        SequenceLogger::logReturn("ATM", "Customer", "transactionFailed");
        return false;
    }
    
    void ejectCard() {
        SequenceLogger::logMessage("ATM", "Customer", "ejectCard()");
        currentCard = nullptr;
    }
};

void displaySequenceDiagram() {
    cout << "\nSEQUENCE DIAGRAM: ATM Withdrawal\n";
    cout << string(70, '=') << endl;
    cout << "\nParticipants:\n";
    cout << "  1. Customer (Actor)\n";
    cout << "  2. ATM (System)\n";
    cout << "  3. ATMCard (Object)\n";
    cout << "  4. BankServer (System)\n";
    cout << "  5. BankAccount (Object)\n";
    cout << "  6. CashDispenser (Hardware)\n\n";
    
    cout << "Message Flow:\n";
    cout << "  Customer -> ATM: insertCard()\n";
    cout << "  ATM -> Customer: cardAccepted\n";
    cout << "  Customer -> ATM: enterPin()\n";
    cout << "  ATM -> ATMCard: validatePin()\n";
    cout << "  ATMCard -> ATM: valid\n";
    cout << "  ATM -> BankServer: verifyAccount()\n";
    cout << "  BankServer -> ATM: verified\n";
    cout << "  Customer -> ATM: selectWithdraw(amount)\n";
    cout << "  ATM -> BankServer: processWithdrawal()\n";
    cout << "  BankServer -> BankAccount: checkBalance()\n";
    cout << "  BankAccount -> BankServer: sufficient\n";
    cout << "  BankServer -> BankAccount: debit()\n";
    cout << "  BankAccount -> BankServer: success\n";
    cout << "  BankServer -> ATM: success\n";
    cout << "  ATM -> CashDispenser: dispenseCash()\n";
    cout << "  CashDispenser -> ATM: cashDispensed\n";
    cout << "  ATM -> Customer: transactionComplete\n\n";
}

int main() {
    cout << "========================================\n";
    cout << "SEQUENCE DIAGRAM IMPLEMENTATION\n";
    cout << "========================================\n";
    
    displaySequenceDiagram();
    
    // Create objects
    ATMCard card("1234-5678-9012-3456", "1234");
    BankAccount account("ACC001", 5000.0);
    BankServer server(&account);
    ATM atm(&server);
    
    // Execute sequence
    cout << "\nEXECUTING SEQUENCE:\n";
    cout << string(70, '=') << endl;
    
    // Step 1: Insert card
    atm.insertCard(&card);
    
    // Step 2: Enter PIN
    if (atm.enterPin("1234")) {
        cout << "\n[Authentication Successful]\n\n";
        
        // Step 3: Withdraw money
        double withdrawAmount = 1000.0;
        if (atm.withdraw(withdrawAmount)) {
            cout << "\n[Transaction Successful]" << endl;
            cout << "Amount withdrawn: $" << withdrawAmount << endl;
            cout << "Remaining balance: $" << account.getBalance() << endl;
        } else {
            cout << "\n[Transaction Failed]" << endl;
        }
    } else {
        cout << "\n[Authentication Failed]\n" << endl;
    }
    
    // Step 4: Eject card
    cout << endl;
    atm.ejectCard();
    
    cout << "\n" << string(70, '=') << endl;
    cout << "Sequence Diagram Execution Complete\n";
    cout << string(70, '=') << endl;
    
    return 0;
}

/*
Sample Output:
========================================
SEQUENCE DIAGRAM IMPLEMENTATION
========================================

SEQUENCE DIAGRAM: ATM Withdrawal
======================================================================

Participants:
  1. Customer (Actor)
  2. ATM (System)
  3. ATMCard (Object)
  4. BankServer (System)
  5. BankAccount (Object)
  6. CashDispenser (Hardware)

Message Flow:
  Customer -> ATM: insertCard()
  ATM -> Customer: cardAccepted
  Customer -> ATM: enterPin()
  ATM -> ATMCard: validatePin()
  ATMCard -> ATM: valid
  ATM -> BankServer: verifyAccount()
  BankServer -> ATM: verified
  Customer -> ATM: selectWithdraw(amount)
  ATM -> BankServer: processWithdrawal()
  BankServer -> BankAccount: checkBalance()
  BankAccount -> BankServer: sufficient
  BankServer -> BankAccount: debit()
  BankAccount -> BankServer: success
  BankServer -> ATM: success
  ATM -> CashDispenser: dispenseCash()
  CashDispenser -> ATM: cashDispensed
  ATM -> Customer: transactionComplete


EXECUTING SEQUENCE:
======================================================================

[SEQUENCE: ATM Withdrawal Process]
======================================================================
Customer             --> ATM                  : insertCard()
ATM                  <-- Customer             : cardAccepted
Customer             --> ATM                  : enterPin(1234)
ATM                  --> ATMCard              : validatePin(1234)
ATMCard              <-- ATM                  : true
ATM                  --> BankServer           : verifyAccount(1234-5678-9012-3456)
BankServer           <-- ATM                  : verified
ATM                  <-- Customer             : pinAccepted

[Authentication Successful]

Customer             --> ATM                  : selectWithdraw(1000.000000)
ATM                  --> BankServer           : processWithdrawal(1000.000000)
BankServer           --> BankAccount          : checkBalance(1000.000000)
BankAccount          <-- BankServer           : sufficient
BankServer           --> BankAccount          : debit(1000.000000)
BankAccount          <-- BankServer           : success
BankServer           <-- ATM                  : success
ATM                  --> CashDispenser        : dispenseCash(1000.000000)
CashDispenser        <-- ATM                  : cashDispensed
ATM                  <-- Customer             : transactionComplete

[Transaction Successful]
Amount withdrawn: $1000
Remaining balance: $4000

ATM                  --> Customer             : ejectCard()

======================================================================
Sequence Diagram Execution Complete
======================================================================
*/
