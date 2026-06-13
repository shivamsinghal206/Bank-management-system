/*
 * ============================================================
 *        BANK MANAGEMENT SYSTEM - C++ Implementation
 * ============================================================
 * Features: Account creation, deposit, withdrawal, balance
 *           inquiry, transaction history, file persistence
 * OOP Concepts: Classes, Inheritance, Encapsulation,
 *               Polymorphism, File Handling
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <ctime>
#include <limits>

using namespace std;


//  UTILITY FUNCTIONS


string getCurrentTimestamp() {
    time_t now = time(nullptr);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buf);
}

void clearScreen() {
    // Cross-platform clear (works on most terminals)
    cout << "\033[2J\033[1;1H";
}

void printLine(char ch = '-', int len = 60) {
    cout << string(len, ch) << "\n";
}

void printHeader(const string& title) {
    printLine('=');
    int pad = (60 - (int)title.size()) / 2;
    cout << string(pad, ' ') << title << "\n";
    printLine('=');
}

bool getConfirmation(const string& prompt) {
    char ch;
    cout << prompt << " (y/n): ";
    cin >> ch;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return tolower(ch) == 'y';
}

double getDoubleInput(const string& prompt, double minVal = 0.01) {
    double val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cout << "  [!] Invalid amount. Please enter a value >= " << minVal << "\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string getStringInput(const string& prompt, int minLen = 1) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        if ((int)s.size() >= minLen) return s;
        cout << "  [!] Input too short. Minimum " << minLen << " characters.\n";
    }
}


//  TRANSACTION CLASS


class Transaction {
public:
    string type;    
    double amount;
    double balanceAfter;
    string timestamp;
    string note;

    Transaction() {}
    Transaction(const string& t, double amt, double bal, const string& n = "")
        : type(t), amount(amt), balanceAfter(bal),
        timestamp(getCurrentTimestamp()), note(n) {}

    // Serialise to a single line
    string serialize() const {
        ostringstream oss;
        oss << fixed << setprecision(2);
        oss << type << "|" << amount << "|" << balanceAfter
            << "|" << timestamp << "|" << note;
        return oss.str();
    }

    // Deserialise from a single line
    static Transaction deserialize(const string& line) {
        Transaction tx;
        istringstream iss(line);
        string tok;
        getline(iss, tok, '|'); tx.type        = tok;
        getline(iss, tok, '|'); tx.amount      = stod(tok);
        getline(iss, tok, '|'); tx.balanceAfter= stod(tok);
        getline(iss, tok, '|'); tx.timestamp   = tok;
        getline(iss, tok, '|'); tx.note        = tok;
        return tx;
    }

    void print() const {
        cout << left << setw(16) << type
            << setw(22) << timestamp
            << right << setw(12) << fixed << setprecision(2) << amount
            << setw(12) << balanceAfter;
        if (!note.empty()) cout << "  (" << note << ")";
        cout << "\n";
    }
};


//  ABSTRACT BASE: BankEntity


class BankEntity {
public:
    virtual void display() const = 0;
    virtual ~BankEntity() {}
};

//  ACCOUNT CLASS  (Inheritance from BankEntity)


class Account : public BankEntity {
private:
    string accountNumber;
    string holderName;
    string pin;           
    double balance;
    string accountType;   
    string createdAt;
    bool   active;
    vector<Transaction> transactions;

public:
    // Constructors
    Account() : balance(0), active(true) {}

    Account(const string& num, const string& name,
            const string& p, double initialDeposit,
            const string& type = "SAVINGS")
        : accountNumber(num), holderName(name), pin(p),
        balance(initialDeposit), accountType(type),
        createdAt(getCurrentTimestamp()), active(true)
    {
        Transaction tx("DEPOSIT", initialDeposit, balance, "Account opening deposit");
        transactions.push_back(tx);
    }

    //  Getters (Encapsulation) 
    string getAccountNumber() const { return accountNumber; }
    string getHolderName()    const { return holderName;    }
    string getAccountType()   const { return accountType;   }
    double getBalance()       const { return balance;       }
    bool   isActive()         const { return active;        }
    string getCreatedAt()     const { return createdAt;     }
    const vector<Transaction>& getTransactions() const { return transactions; }

    //  PIN Verification 
    bool verifyPin(const string& inputPin) const {
        return pin == inputPin;
    }

    void changePin(const string& newPin) { pin = newPin; }

    //  Core Banking Operations 
    bool deposit(double amount, const string& note = "") {
        if (amount <= 0) return false;
        balance += amount;
        transactions.emplace_back("DEPOSIT", amount, balance, note);
        return true;
    }

    bool withdraw(double amount, const string& note = "") {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        transactions.emplace_back("WITHDRAWAL", amount, balance, note);
        return true;
    }

    bool transferOut(double amount, const string& toAcc) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        transactions.emplace_back("TRANSFER_OUT", amount, balance, "To: " + toAcc);
        return true;
    }

    void transferIn(double amount, const string& fromAcc) {
        balance += amount;
        transactions.emplace_back("TRANSFER_IN", amount, balance, "From: " + fromAcc);
    }

    void deactivate() { active = false; }

    //  Display (Polymorphism) 
    void display() const override {
        printLine();
        cout << "  Account Number : " << accountNumber   << "\n"
            << "  Account Holder : " << holderName      << "\n"
            << "  Account Type   : " << accountType     << "\n"
            << "  Balance        : INR " << fixed << setprecision(2) << balance << "\n"
            << "  Status         : " << (active ? "ACTIVE" : "CLOSED") << "\n"
            << "  Created At     : " << createdAt       << "\n";
        printLine();
    }

    void printMiniStatement(int count = 5) const {
        cout << "\n  Last " << count << " transactions:\n";
        printLine('-', 72);
        cout << left  << setw(16) << "Type"
            << setw(22) << "Date & Time"
            << right << setw(12) << "Amount(INR)"
            << setw(12) << "Balance(INR)" << "\n";
        printLine('-', 72);
        int start = max(0, (int)transactions.size() - count);
        for (int i = start; i < (int)transactions.size(); ++i)
            transactions[i].print();
        printLine('-', 72);
    }

    void printFullStatement() const {
        cout << "\n  Full Transaction History (" << transactions.size() << " records):\n";
        printLine('-', 72);
        cout << left  << setw(16) << "Type"
            << setw(22) << "Date & Time"
            << right << setw(12) << "Amount(INR)"
            << setw(12) << "Balance(INR)" << "\n";
        printLine('-', 72);
        for (const auto& tx : transactions) tx.print();
        printLine('-', 72);
    }

    //  File Serialization 
    string serialize() const {
        ostringstream oss;
        oss << fixed << setprecision(2);
        oss << "ACCOUNT\n"
            << accountNumber << "\n"
            << holderName    << "\n"
            << pin           << "\n"
            << balance       << "\n"
            << accountType   << "\n"
            << createdAt     << "\n"
            << (active ? "1" : "0") << "\n"
            << transactions.size() << "\n";
        for (const auto& tx : transactions)
            oss << tx.serialize() << "\n";
        return oss.str();
    }

    static Account deserialize(istream& in) {
        Account acc;
        getline(in, acc.accountNumber);
        getline(in, acc.holderName);
        getline(in, acc.pin);
        string tmp;
        getline(in, tmp); acc.balance = stod(tmp);
        getline(in, acc.accountType);
        getline(in, acc.createdAt);
        getline(in, tmp); acc.active = (tmp == "1");
        getline(in, tmp); int txCount = stoi(tmp);
        for (int i = 0; i < txCount; ++i) {
            getline(in, tmp);
            acc.transactions.push_back(Transaction::deserialize(tmp));
        }
        return acc;
    }
};

//  BANK CLASS  (Core Controller)


class Bank {
private:
    string   bankName;
    string   dataFile;
    vector<Account> accounts;
    int      nextAccNumber;

    //  Generate unique account number 
    string generateAccountNumber() {
        ostringstream oss;
        oss << "ACC" << setw(6) << setfill('0') << nextAccNumber++;
        return oss.str();
    }

    //  Find account by number 
    Account* findAccount(const string& num) {
        for (auto& acc : accounts)
            if (acc.getAccountNumber() == num) return &acc;
        return nullptr;
    }

    // Authenticate session 
    Account* authenticate() {
        string num, pin;
        cout << "  Account Number : "; getline(cin, num);
        cout << "  PIN            : "; getline(cin, pin);

        Account* acc = findAccount(num);
        if (!acc) {
            cout << "\n  [!] Account not found.\n";
            return nullptr;
        }
        if (!acc->isActive()) {
            cout << "\n  [!] This account has been closed.\n";
            return nullptr;
        }
        if (!acc->verifyPin(pin)) {
            cout << "\n  [!] Incorrect PIN.\n";
            return nullptr;
        }
        return acc;
    }

public:
    //  Constructor 
    Bank(const string& name, const string& file = "bank_data.txt")
        : bankName(name), dataFile(file), nextAccNumber(100001)
    {
        loadFromFile();
    }

    // File I/O 
    void saveToFile() const {
        ofstream out(dataFile);
        if (!out) {
            cerr << "  [!] Error: Cannot write to file " << dataFile << "\n";
            return;
        }
        out << nextAccNumber << "\n";
        for (const auto& acc : accounts)
            out << acc.serialize();
        out.close();
    }

    void loadFromFile() {
        ifstream in(dataFile);
        if (!in) return;  

        string tmp;
        getline(in, tmp);
        nextAccNumber = stoi(tmp);

        while (getline(in, tmp)) {
            if (tmp == "ACCOUNT") {
                Account acc = Account::deserialize(in);
                accounts.push_back(acc);
            }
        }
        in.close();
    }


    //  MENU OPERATIONS


    void createAccount() {
        printHeader("OPEN NEW ACCOUNT");
        string name = getStringInput("  Full Name      : ", 3);
        string pin, confirmPin;

        while (true) {
            cout << "  Set PIN (4-6 digits): "; getline(cin, pin);
            if (pin.size() < 4 || pin.size() > 6 ||
                pin.find_first_not_of("0123456789") != string::npos) {
                cout << "  [!] PIN must be 4-6 digits only.\n";
                continue;
            }
            cout << "  Confirm PIN          : "; getline(cin, confirmPin);
            if (pin == confirmPin) break;
            cout << "  [!] PINs do not match. Try again.\n";
        }

        cout << "  Account Type (1=SAVINGS / 2=CURRENT): ";
        int choice; cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string type = (choice == 2) ? "CURRENT" : "SAVINGS";

        double initial = getDoubleInput("  Opening Deposit (INR, min 500): ", 500.0);

        string num = generateAccountNumber();
        accounts.emplace_back(num, name, pin, initial, type);
        saveToFile();

        cout << "\n  ✔ Account created successfully!\n";
        cout << "  Your Account Number: " << num << "\n";
        cout << "  Keep it safe!\n";
    }

    void depositMoney() {
        printHeader("DEPOSIT");
        Account* acc = authenticate();
        if (!acc) return;

        acc->display();
        double amt = getDoubleInput("  Deposit Amount (INR): ");
        string note = getStringInput("  Note (press Enter to skip): ", 0);

        if (acc->deposit(amt, note.empty() ? "Cash deposit" : note)) {
            saveToFile();
            cout << "\n  ✔ INR " << fixed << setprecision(2) << amt
                << " deposited. New Balance: INR "
                << acc->getBalance() << "\n";
        } else {
            cout << "\n  [!] Deposit failed.\n";
        }
    }

    void withdrawMoney() {
        printHeader("WITHDRAWAL");
        Account* acc = authenticate();
        if (!acc) return;

        acc->display();
        double amt = getDoubleInput("  Withdrawal Amount (INR): ");

        if (amt > acc->getBalance()) {
            cout << "\n  [!] Insufficient funds. Available: INR "
                << fixed << setprecision(2) << acc->getBalance() << "\n";
            return;
        }

        string note = getStringInput("  Note (press Enter to skip): ", 0);

        if (acc->withdraw(amt, note.empty() ? "Cash withdrawal" : note)) {
            saveToFile();
            cout << "\n  ✔ INR " << fixed << setprecision(2) << amt
                << " withdrawn. Remaining Balance: INR "
                << acc->getBalance() << "\n";
        } else {
            cout << "\n  [!] Withdrawal failed.\n";
        }
    }

    void checkBalance() {
        printHeader("BALANCE INQUIRY");
        Account* acc = authenticate();
        if (!acc) return;

        acc->display();
        acc->printMiniStatement(5);
    }

    void transferFunds() {
        printHeader("FUND TRANSFER");
        cout << "  --- Source Account ---\n";
        Account* src = authenticate();
        if (!src) return;

        cout << "\n  Destination Account Number: ";
        string destNum; getline(cin, destNum);

        Account* dest = findAccount(destNum);
        if (!dest) { cout << "\n  [!] Destination account not found.\n"; return; }
        if (!dest->isActive()) { cout << "\n  [!] Destination account is closed.\n"; return; }
        if (src->getAccountNumber() == destNum) { cout << "\n  [!] Cannot transfer to same account.\n"; return; }

        cout << "  Beneficiary: " << dest->getHolderName() << "\n";
        if (!getConfirmation("  Confirm beneficiary?")) return;

        double amt = getDoubleInput("  Transfer Amount (INR): ");

        if (amt > src->getBalance()) {
            cout << "\n  [!] Insufficient funds.\n"; return;
        }

        src->transferOut(amt, destNum);
        dest->transferIn(amt, src->getAccountNumber());
        saveToFile();

        cout << "\n  ✔ INR " << fixed << setprecision(2) << amt
            << " transferred to " << dest->getHolderName()
            << " (" << destNum << ")\n"
            << "  Your remaining balance: INR " << src->getBalance() << "\n";
    }

    void viewFullStatement() {
        printHeader("ACCOUNT STATEMENT");
        Account* acc = authenticate();
        if (!acc) return;
        acc->display();
        acc->printFullStatement();
    }

    void changePin() {
        printHeader("CHANGE PIN");
        Account* acc = authenticate();
        if (!acc) return;

        string newPin, confirmPin;
        while (true) {
            cout << "  New PIN (4-6 digits): "; getline(cin, newPin);
            if (newPin.size() < 4 || newPin.size() > 6 ||
                newPin.find_first_not_of("0123456789") != string::npos) {
                cout << "  [!] PIN must be 4-6 digits only.\n";
                continue;
            }
            cout << "  Confirm New PIN     : "; getline(cin, confirmPin);
            if (newPin == confirmPin) break;
            cout << "  [!] PINs do not match.\n";
        }

        acc->changePin(newPin);
        saveToFile();
        cout << "\n  ✔ PIN changed successfully.\n";
    }

    void closeAccount() {
        printHeader("CLOSE ACCOUNT");
        cout << "  [WARNING] This action is irreversible.\n\n";
        Account* acc = authenticate();
        if (!acc) return;

        acc->display();
        if (!getConfirmation("  Are you sure you want to close this account?")) return;

        if (acc->getBalance() > 0) {
            cout << "  Remaining balance INR " << fixed << setprecision(2)
                << acc->getBalance() << " will be refunded.\n";
        }

        acc->deactivate();
        saveToFile();
        cout << "\n  ✔ Account closed successfully.\n";
    }

    // ADMIN: list all accounts
    void listAllAccounts() {
        printHeader("ALL ACCOUNTS (ADMIN VIEW)");
        if (accounts.empty()) { cout << "  No accounts found.\n"; return; }

        cout << left
            << setw(12) << "Acc. No."
            << setw(20) << "Holder Name"
            << setw(10) << "Type"
            << right << setw(14) << "Balance (INR)"
            << setw(8) << "Status" << "\n";
        printLine('-');

        for (const auto& acc : accounts) {
            cout << left
                << setw(12) << acc.getAccountNumber()
                << setw(20) << acc.getHolderName()
                << setw(10) << acc.getAccountType()
                << right << setw(14) << fixed << setprecision(2) << acc.getBalance()
                << setw(8) << (acc.isActive() ? "Active" : "Closed") << "\n";
        }
        printLine('-');
        cout << "  Total accounts: " << accounts.size() << "\n";
    }


    //  MAIN MENU LOOP

    void run() {
        while (true) {
            clearScreen();
            printHeader(bankName);
            cout << "\n"
                << "  1. Open New Account\n"
                << "  2. Deposit Money\n"
                << "  3. Withdraw Money\n"
                << "  4. Check Balance & Mini Statement\n"
                << "  5. Fund Transfer\n"
                << "  6. Full Account Statement\n"
                << "  7. Change PIN\n"
                << "  8. Close Account\n"
                << "  9. View All Accounts (Admin)\n"
                << "  0. Exit\n\n";
            printLine();
            cout << "  Choose an option: ";

            int choice;
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\n";
            switch (choice) {
                case 1: createAccount();    break;
                case 2: depositMoney();     break;
                case 3: withdrawMoney();    break;
                case 4: checkBalance();     break;
                case 5: transferFunds();    break;
                case 6: viewFullStatement();break;
                case 7: changePin();        break;
                case 8: closeAccount();     break;
                case 9: listAllAccounts();  break;
                case 0:
                    cout << "  Thank you for banking with us. Goodbye!\n\n";
                    return;
                default:
                    cout << "  [!] Invalid option. Please choose 0-9.\n";
            }

            cout << "\n  Press Enter to continue...";
            cin.get();
        }
    }
};


//  ENTRY POINT


int main() {
    Bank myBank("SECURE BANK MANAGEMENT SYSTEM", "bank_data.txt");
    myBank.run();
    return 0;
}
