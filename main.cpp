#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

const int MAX_ACCOUNTS = 100;
const string DATA_FILE = "accounts.txt";

// --- Forward declarations for functions ---
void writeAllDataToFile(int accountNumbers[], string holderNames[], double balances[], int accountCount);

// Function to display the menu
void showMenu() {
    cout << "\n========================================\n";
    cout << "     BANK ACCOUNT MANAGEMENT SYSTEM\n";
    cout << "========================================\n";
    cout << "1. Create Account\n";
    cout << "2. Deposit Money\n";
    cout << "3. Withdraw Money\n";
    cout << "4. Balance Inquiry\n";
    cout << "5. Exit\n";
    cout << "========================================\n";
}

// Function to find an account and return its index
int findAccountIndex(int accountNumbers[], int accountCount, int accNum) {
    for (int i = 0; i < accountCount; i++) {
        if (accountNumbers[i] == accNum) {
            return i;
        }
    }
    return -1;
}

// Function to create a new account
void createAccount(int accountNumbers[], string holderNames[], double balances[], int &accountCount) {
    if (accountCount >= MAX_ACCOUNTS) {
        cout << "Account limit reached.\n";
        return;
    }

    int newAccNum;
    cout << "Enter new account number: ";
    cin >> newAccNum;

    if (findAccountIndex(accountNumbers, accountCount, newAccNum) != -1) {
        cout << "Account with this number already exists.\n";
    } else {
        accountNumbers[accountCount] = newAccNum;
        cout << "Enter account holder full name: ";
        getline(cin >> ws, holderNames[accountCount]);
        cout << "Enter opening balance: ";
        cin >> balances[accountCount];
        accountCount++;
        cout << "Account created successfully.\n";
        
        // Save immediately after creating
        writeAllDataToFile(accountNumbers, holderNames, balances, accountCount);
    }
}

// Function to deposit money
void depositMoney(int accountNumbers[], string holderNames[], double balances[], int accountCount) {
    int accNum;
    cout << "Enter account number: ";
    cin >> accNum;

    int index = findAccountIndex(accountNumbers, accountCount, accNum);

    if (index == -1) {
        cout << "Account not found.\n";
    } else {
        double amount;
        cout << "Enter deposit amount: ";
        cin >> amount;
        if (amount > 0) {
            balances[index] += amount;
            cout << "Deposit successful. New balance: Rs. " << balances[index] << "\n";
            
            // Save immediately after depositing
            writeAllDataToFile(accountNumbers, holderNames, balances, accountCount);
        } else {
            cout << "Amount must be greater than zero.\n";
        }
    }
}

// Function to withdraw money
void withdrawMoney(int accountNumbers[], string holderNames[], double balances[], int accountCount) {
    int accNum;
    cout << "Enter account number: ";
    cin >> accNum;

    int index = findAccountIndex(accountNumbers, accountCount, accNum);

    if (index == -1) {
        cout << "Account not found.\n";
    } else {
        double amount;
        cout << "Enter withdrawal amount: ";
        cin >> amount;
        if (amount <= 0) {
            cout << "Amount must be greater than zero.\n";
        } else if (amount > balances[index]) {
            cout << "Transaction rejected: insufficient balance.\n";
        } else {
            balances[index] -= amount;
            cout << "Withdrawal successful. New balance: Rs. " << balances[index] << "\n";
            
            // Save immediately after withdrawing
            writeAllDataToFile(accountNumbers, holderNames, balances, accountCount);
        }
    }
}

// Function for balance inquiry
void balanceInquiry(int accountNumbers[], string holderNames[], double balances[], int accountCount) {
    int accNum;
    cout << "Enter account number: ";
    cin >> accNum;

    int index = findAccountIndex(accountNumbers, accountCount, accNum);

    if (index == -1) {
        cout << "Account not found.\n";
    } else {
        cout << "\nAccount Number : " << accountNumbers[index] << "\n";
        cout << "Account Holder : " << holderNames[index] << "\n";
        cout << fixed << setprecision(2);
        cout << "Current Balance: Rs. " << balances[index] << "\n";
    }
}

// Function to load all accounts from the file
void loadAccounts(int accountNumbers[], string holderNames[], double balances[], int &accountCount) {
    ifstream inputFile(DATA_FILE.c_str());
    if (inputFile) {
        while (accountCount < MAX_ACCOUNTS &&
               inputFile >> accountNumbers[accountCount]
                         >> quoted(holderNames[accountCount])
                         >> balances[accountCount]) {
            accountCount++;
        }
        inputFile.close();
        cout << accountCount << " account(s) loaded from file.\n";
    }
}

// Function to save all accounts to the file
void writeAllDataToFile(int accountNumbers[], string holderNames[], double balances[], int accountCount) {
    ofstream outputFile(DATA_FILE.c_str());
    if (outputFile) {
        for (int i = 0; i < accountCount; i++) {
            outputFile << accountNumbers[i] << " "
                       << quoted(holderNames[i]) << " "
                       << balances[i] << "\n";
        }
        outputFile.close();
    } else {
        cout << "Error: Could not save account data.\n";
    }
}

int main() {
    int accountNumbers[MAX_ACCOUNTS];
    string holderNames[MAX_ACCOUNTS];
    double balances[MAX_ACCOUNTS];
    int accountCount = 0;

    loadAccounts(accountNumbers, holderNames, balances, accountCount);

    int choice;
    do {
        showMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "\n";

        switch (choice) {
            case 1:
                createAccount(accountNumbers, holderNames, balances, accountCount);
                break;
            case 2:
                depositMoney(accountNumbers, holderNames, balances, accountCount);
                break;
            case 3:
                withdrawMoney(accountNumbers, holderNames, balances, accountCount);
                break;
            case 4:
                balanceInquiry(accountNumbers, holderNames, balances, accountCount);
                break;
            case 5:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please select 1 to 5.\n";
        }

    } while (choice != 5);

    return 0;
}