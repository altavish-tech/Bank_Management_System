#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
using namespace std;

class Account {
private:
    int accNo;
    string name;
    float balance;

public:
    Account() : accNo(0), name(""), balance(0.0f) {}

    void create() {
        cout << "\nEnter New Account Number: ";
        cin >> accNo;
        cin.ignore();
        cout << "Enter Account Holder Name: ";
        getline(cin, name);
        cout << "Enter Initial Deposit Amount: ₹";
        cin >> balance;
    }

    void show() const {
        cout << left << setw(10) << accNo
             << setw(25) << name
             << "₹" << fixed << setprecision(2) << balance << endl;
    }

    int getAccNo() const { return accNo; }
    string getName() const { return name; }
    float getBalance() const { return balance; }

    void deposit(float amt) {
        balance= balance + amt;
    }

    bool withdraw(float amt) {
        if (amt > balance) {
            cout << "Insufficient Balance. Transaction Declined.\n";
            return false;
        }
        balance = balance - amt;
        return true;
    }

    void writeToFile(ofstream& out) const {
        out.write((char*)this, sizeof(*this));
    }

    bool readFromFile(ifstream& in) {
        in.read((char*)this, sizeof(*this));
        return in.gcount() == sizeof(*this);
    }
};

vector<Account> accounts;
const string DB_FILE = "bankdata.dat";

// Load all accounts from file
void loadAccounts() {
    accounts.clear();
    ifstream file(DB_FILE, ios::binary);
    if (!file) return;

    Account temp;
    while (temp.readFromFile(file)) {
        accounts.push_back(temp);
    }
    file.close();
}

// Save all accounts to file
void saveAccounts() {
    ofstream file(DB_FILE, ios::binary | ios::trunc);
    for (const auto& acc : accounts)
        acc.writeToFile(file);
    file.close();
}

// Find account index by account number
int findAccountIndex(int accNo) {
    for (size_t i = 0; i < accounts.size(); ++i)
        if (accounts[i].getAccNo() == accNo)
            return i;
    return -1;
}

// Delete account by accNo and name
void deleteAccount() {
    int accNo;
    string name;
    cout << "\nEnter Account Number to Delete: ";
    cin >> accNo;
    cin.ignore();
    cout << "Enter Full Name of the Account Holder: ";
    getline(cin, name);

    bool found = false;
    for (auto it = accounts.begin(); it != accounts.end(); ++it) {
        if (it->getAccNo() == accNo && it->getName() == name) {
            accounts.erase(it);
            saveAccounts();
            cout << "Account has been successfully deleted from the bank records.\n";
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "No matching account found with the given credentials.\n";
    }
}

// Main menu
void showMenu() {
    cout << "\n========== BANK MANAGEMENT SYSTEM ==========\n";
    cout << "1. Open New Account\n";
    cout << "2. View All Customer Accounts\n";
    cout << "3. Search Customer Account\n";
    cout << "4. Deposit Amount\n";
    cout << "5. Withdraw Amount\n";
    cout << "6. Close an Account (Delete)\n";
    cout << "7. Exit\n";
    cout << "===========================================\n";
}

int main() {
    loadAccounts();
    int choice;
    do {
        showMenu();
        cout << "Please select an option (1-7): ";
        cin >> choice;

        if (choice == 1) {
            Account acc;
            acc.create();
            accounts.push_back(acc);
            saveAccounts();
            cout << "Account successfully opened. Welcome to the bank!\n";

        } else if (choice == 2) {
            if (accounts.empty()) {
                cout << "\nNo customer account found in the bank records.\n";
            } else {
                cout << "\nList of All Accounts:\n";
                cout << left << setw(10) << "Acc No"
                     << setw(25) << "Account Holder"
                     << "Balance\n";
                cout << "------------------------------------------------------\n";
                for (const auto& acc : accounts)
                    acc.show();
            }

        } else if (choice == 3) {
            int accNo;
            cout << "Enter Account Number: ";
            cin >> accNo;
            int index = findAccountIndex(accNo);
            if (index != -1) {
                cout << "\nAccount Details:\n";
                accounts[index].show();
            } else {
                cout << "Account not found. Please verify the number.\n";
            }

        } else if (choice == 4) {
            int accNo;
            float amt;
            cout << "Enter Account Number: ";
            cin >> accNo;
            int index = findAccountIndex(accNo);
            if (index != -1) {
                cout << "Enter Amount to Deposit: ₹";
                cin >> amt;
                accounts[index].deposit(amt);
                saveAccounts();
                cout << "Amount has been successfully deposited.\n";
            } else {
                cout << "Account not found.\n";
            }

        } else if (choice == 5) {
            int accNo;
            float amt;
            cout << "Enter Account Number: ";
            cin >> accNo;
            int index = findAccountIndex(accNo);
            if (index != -1) {
                cout << "Enter Amount to Withdraw: ₹";
                cin >> amt;
                if (accounts[index].withdraw(amt)) {
                    saveAccounts();
                    cout << "Please collect your cash. Transaction successful.\n";
                }
            } else {
                cout << "Account not found.\n";
            }

        } else if (choice == 6) {
            deleteAccount();

        } else if (choice != 7) {
            cout << "Invalid input. Please try again.\n";
        }

    } while (choice != 7);

    cout << "\nThank you for banking with us. Have a great day!\n";
    return 0;
}
