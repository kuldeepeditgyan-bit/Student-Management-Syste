#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>
using namespace std;

const string DATA_FILE = "accounts.txt";

struct Account {
    long long number;
    string name;
    double balance;
};

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

long long readNumber(const string& prompt) {
    long long value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid account number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readAmount(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Enter a valid non-negative amount.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readName(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        if (!value.empty() && value.find('|') == string::npos) return value;
        cout << "Name cannot be empty or contain the | character.\n";
    }
}

vector<Account> loadAccounts() {
    vector<Account> accounts;
    ifstream file(DATA_FILE);
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string numberText, name, balanceText;
        if (getline(ss, numberText, '|') &&
            getline(ss, name, '|') &&
            getline(ss, balanceText)) {
            try {
                accounts.push_back({stoll(numberText), name, stod(balanceText)});
            } catch (...) {
                // Ignore malformed records.
            }
        }
    }
    return accounts;
}

bool saveAccounts(const vector<Account>& accounts) {
    ofstream file(DATA_FILE, ios::trunc);
    if (!file) {
        cout << "Error: Unable to save account data.\n";
        return false;
    }
    for (const Account& a : accounts) {
        file << a.number << '|' << a.name << '|'
             << fixed << setprecision(2) << a.balance << '\n';
    }
    return true;
}

int findAccount(const vector<Account>& accounts, long long number) {
    for (size_t i = 0; i < accounts.size(); ++i)
        if (accounts[i].number == number) return static_cast<int>(i);
    return -1;
}

void createAccount(vector<Account>& accounts) {
    cout << "\n--- Create Account ---\n";
    Account a;
    a.number = readNumber("Enter account number: ");
    if (findAccount(accounts, a.number) != -1) {
        cout << "This account number already exists.\n";
        return;
    }
    a.name = readName("Enter account holder name: ");
    a.balance = readAmount("Enter opening balance: ");
    accounts.push_back(a);
    if (saveAccounts(accounts)) cout << "Account created successfully.\n";
}

void displayAccounts(const vector<Account>& accounts) {
    if (accounts.empty()) {
        cout << "\nNo accounts found.\n";
        return;
    }
    cout << "\n" << left << setw(20) << "Account Number"
         << setw(28) << "Account Holder" << "Balance\n";
    cout << string(65, '-') << '\n';
    for (const Account& a : accounts) {
        cout << left << setw(20) << a.number
             << setw(28) << a.name.substr(0, 26)
             << fixed << setprecision(2) << a.balance << '\n';
    }
}

void checkBalance(const vector<Account>& accounts) {
    long long number = readNumber("Enter account number: ");
    int i = findAccount(accounts, number);
    if (i == -1) {
        cout << "Account not found.\n";
        return;
    }
    cout << "Account Holder: " << accounts[i].name << '\n'
         << "Available Balance: Rs. " << fixed << setprecision(2)
         << accounts[i].balance << '\n';
}

void depositMoney(vector<Account>& accounts) {
    long long number = readNumber("Enter account number: ");
    int i = findAccount(accounts, number);
    if (i == -1) {
        cout << "Account not found.\n";
        return;
    }
    double amount;
    do {
        amount = readAmount("Enter deposit amount: ");
        if (amount <= 0) cout << "Amount must be greater than zero.\n";
    } while (amount <= 0);
    accounts[i].balance += amount;
    if (saveAccounts(accounts))
        cout << "Deposit successful. New balance: Rs. "
             << fixed << setprecision(2) << accounts[i].balance << '\n';
}

void withdrawMoney(vector<Account>& accounts) {
    long long number = readNumber("Enter account number: ");
    int i = findAccount(accounts, number);
    if (i == -1) {
        cout << "Account not found.\n";
        return;
    }
    double amount;
    do {
        amount = readAmount("Enter withdrawal amount: ");
        if (amount <= 0) cout << "Amount must be greater than zero.\n";
    } while (amount <= 0);
    if (amount > accounts[i].balance) {
        cout << "Insufficient balance. Transaction cancelled.\n";
        return;
    }
    accounts[i].balance -= amount;
    if (saveAccounts(accounts))
        cout << "Withdrawal successful. Remaining balance: Rs. "
             << fixed << setprecision(2) << accounts[i].balance << '\n';
}

void showMenu() {
    cout << "\n====== BANK MANAGEMENT APPLICATION ======\n"
         << "1. Create Account\n"
         << "2. Display All Accounts\n"
         << "3. Deposit Money\n"
         << "4. Withdraw Money\n"
         << "5. Check Balance\n"
         << "6. Exit\n"
         << "=========================================\n";
}

int main() {
    vector<Account> accounts = loadAccounts();
    cout << "Welcome to the Bank Management Application\n"
         << "Educational simulation only; not connected to a real bank.\n";
    while (true) {
        showMenu();
        int choice = readInt("Enter your choice (1-6): ");
        switch (choice) {
            case 1: createAccount(accounts); break;
            case 2: displayAccounts(accounts); break;
            case 3: depositMoney(accounts); break;
            case 4: withdrawMoney(accounts); break;
            case 5: checkBalance(accounts); break;
            case 6:
                cout << "Thank you for using the application. Goodbye!\n";
                return 0;
            default: cout << "Invalid choice. Select 1 to 6.\n";
        }
    }
}
