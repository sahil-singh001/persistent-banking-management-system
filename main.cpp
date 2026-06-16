#include "bank.h"

#include <iostream>
#include <limits>
#include <string>

using namespace std;

static void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static string readLine(const string& prompt) {
    cout << prompt;
    string value;
    getline(cin >> ws, value);
    return value;
}

static double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        clearInput();
        cout << "Invalid number. Try again.\n";
    }
}

static int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        clearInput();
        cout << "Invalid choice. Try again.\n";
    }
}

static void accountSession(Bank& bank, const string& accNo) {
    while (true) {
        cout << "\n========== ACCOUNT MENU ==========" << '\n';
        cout << "1. Deposit\n";
        cout << "2. Withdraw\n";
        cout << "3. Calculate Interest\n";
        cout << "4. Apply Monthly Fees\n";
        cout << "5. Display Statement\n";
        cout << "6. Transfer Funds\n";
        cout << "7. Change PIN\n";
        cout << "8. Logout\n";

        int choice = readInt("Select Option: ");

        if (choice == 8) {
            cout << "Logged out.\n";
            break;
        }

        Account* account = bank.findAccount(accNo);
        if (!account) {
            cout << "Account no longer exists.\n";
            break;
        }

        switch (choice) {
            case 1: {
                double amount = readDouble("Enter deposit amount: ");
                account->deposit(amount);
                cout << "Deposit complete.\n";
                break;
            }

            case 2: {
                double amount = readDouble("Enter withdrawal amount: ");
                account->withdraw(amount);
                cout << "Withdrawal processed.\n";
                break;
            }

            case 3: {
                double interest = account->calculateInterest();
                cout << "Interest credited: $" << fixed << setprecision(2) << interest << '\n';
                break;
            }

            case 4:
                account->applyMonthlyFees();
                cout << "Monthly fees applied.\n";
                break;

            case 5:
                account->displayStatement();
                break;

            case 6: {
                string toAcc = readLine("Enter destination account number: ");
                double amount = readDouble("Enter transfer amount: ");
                if (bank.transferFunds(accNo, toAcc, amount)) {
                    cout << "Transfer successful.\n";
                } else {
                    cout << "Transfer failed.\n";
                }
                break;
            }

            case 7: {
                string oldPin = readLine("Enter current PIN: ");
                string newPin = readLine("Enter new PIN: ");
                if (bank.changeAccountPin(accNo, oldPin, newPin)) {
                    cout << "PIN changed successfully.\n";
                } else {
                    cout << "PIN change failed.\n";
                }
                break;
            }

            default:
                cout << "Invalid option.\n";
        }
    }
}

int main() {
    Bank bank;
    const string dataFile = "bank_data.txt";
    bank.loadAccounts(dataFile);

    while (true) {
        cout << "\n========== BANK MENU ==========" << '\n';
        cout << "1. Create Savings Account\n";
        cout << "2. Create Checking Account\n";
        cout << "3. Create Premium Account\n";
        cout << "4. Login to Account\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Show Bank Analytics\n";
        cout << "7. Apply Monthly Processing\n";
        cout << "8. Save Accounts\n";
        cout << "9. Exit\n";

        int choice = readInt("Select Option: ");

        try {
            switch (choice) {
                case 1: {
                    string accNo = readLine("Enter account number: ");
                    string name = readLine("Enter account holder name: ");
                    double balance = readDouble("Enter initial balance: ");
                    string pin = readLine("Set PIN: ");
                    double rate = readDouble("Enter interest rate (%): ");
                    double minBal = readDouble("Enter minimum balance: ");

                    bank.createSavingsAccount(accNo, name, balance, pin, rate, minBal);
                    cout << "Savings account created.\n";
                    break;
                }

                case 2: {
                    string accNo = readLine("Enter account number: ");
                    string name = readLine("Enter account holder name: ");
                    double balance = readDouble("Enter initial balance: ");
                    string pin = readLine("Set PIN: ");
                    double limit = readDouble("Enter overdraft limit: ");

                    bank.createCheckingAccount(accNo, name, balance, pin, limit);
                    cout << "Checking account created.\n";
                    break;
                }

                case 3: {
                    string accNo = readLine("Enter account number: ");
                    string name = readLine("Enter account holder name: ");
                    double balance = readDouble("Enter initial balance: ");
                    string pin = readLine("Set PIN: ");
                    double rate = readDouble("Enter interest rate (%): ");
                    double minBal = readDouble("Enter minimum balance: ");
                    double cashback = readDouble("Enter cashback rate (%): ");

                    bank.createPremiumAccount(accNo, name, balance, pin, rate, minBal, cashback);
                    cout << "Premium account created.\n";
                    break;
                }

                case 4: {
                    string accNo = readLine("Enter account number: ");
                    string pin = readLine("Enter PIN: ");

                    if (bank.authenticate(accNo, pin)) {
                        cout << "Login successful.\n";
                        accountSession(bank, accNo);
                    } else {
                        cout << "Invalid account number or PIN.\n";
                    }
                    break;
                }

                case 5:
                    bank.displayAllAccounts();
                    break;

                case 6:
                    bank.showAnalytics();
                    break;

                case 7:
                    bank.applyMonthlyProcessing();
                    cout << "Monthly processing complete.\n";
                    break;

                case 8:
                    bank.saveAccounts(dataFile);
                    cout << "Accounts saved to file.\n";
                    break;

                case 9:
                    bank.saveAccounts(dataFile);
                    cout << "Accounts saved. Exiting...\n";
                    return 0;

                default:
                    cout << "Invalid option.\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    }
}
