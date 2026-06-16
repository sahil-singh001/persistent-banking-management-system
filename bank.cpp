#include "bank.h"

#include <sstream>
#include <algorithm>
#include <ctime>
#include <iomanip> 
#include <stdexcept>
#include <limits>

using namespace std;

namespace {
    string formatMoney(double value) {
        ostringstream oss;
        oss << fixed << setprecision(2) << value;
        return oss.str();
    }

    vector<string> split(const string& line, char delim) {
        vector<string> parts;
        string item;
        stringstream ss(line);
        while (getline(ss, item, delim)) {
            parts.push_back(item);
        }
        return parts;
    }

string nowTimestamp() {
    time_t t = time(nullptr);

    tm* tmPtr = localtime(&t);

    char buffer[32];
    strftime(buffer,
             sizeof(buffer),
             "%Y-%m-%d %H:%M:%S",
             tmPtr);

    return string(buffer);
}



    bool parseDouble(const string& s, double& out) {
        try {
            size_t idx = 0;
            out = stod(s, &idx);
            return idx == s.size();
        } catch (...) {
            return false;
        }
    }

    bool parseInt(const string& s, int& out) {
        try {
            size_t idx = 0;
            long v = stol(s, &idx);
            if (idx != s.size()) return false;
            if (v < numeric_limits<int>::min() || v > numeric_limits<int>::max()) return false;
            out = static_cast<int>(v);
            return true;
        } catch (...) {
            return false;
        }
    }
}
string Account::currentTimestamp() const {
    return nowTimestamp();
}

// ================= STATIC MEMBERS =================
double Account::totalBankProfit = 0.0;
double Account::totalInterestPaid = 0.0;

// ================= ACCOUNT =================
Account::Account(const string& accNo,
                 const string& name,
                 double bal,
                 const string& accountPin)
    : accountNumber(accNo),
      accountHolderName(name),
      balance(bal),
      pin(accountPin) {}

void Account::addTransaction(const string& description, double amount) {
    transactionHistory.emplace_back(currentTimestamp(), description, amount);
}



void Account::displayStatement() const {
    cout << "\n-----------------------------\n";
    cout << "Account Number: " << accountNumber << '\n';
    cout << "Holder Name: " << accountHolderName << '\n';
    cout << "Balance: $" << fixed << setprecision(2) << balance << '\n';

    cout << "Recent Transactions:\n";
    if (transactionHistory.empty()) {
        cout << "- No transactions yet\n";
    } else {
        for (const auto& t : transactionHistory) {
            cout << "- [" << t.timestamp << "] "
                 << t.description;
            if (t.amount != 0.0) {
                cout << " ($" << fixed << setprecision(2) << t.amount << ")";
            }
            cout << '\n';
        }
    }
}


const string& Account::getAccountNumber() const {
    return accountNumber;
}

const string& Account::getHolderName() const {
    return accountHolderName;
}

double Account::getBalance() const {
    return balance;
}

bool Account::verifyPin(const string& enteredPin) const {
    return pin == enteredPin;
}

void Account::changePin(const string& oldPin, const string& newPin) {
    if (!verifyPin(oldPin)) {
        throw invalid_argument("Invalid current PIN.");
    }
    if (newPin.empty()) {
        throw invalid_argument("New PIN cannot be empty.");
    }
    pin = newPin;
    addTransaction("PIN changed");
}

Account::~Account() = default;

// ================= SAVINGS =================
SavingsAccount::SavingsAccount(const string& accNo,
                               const string& name,
                               double bal,
                               const string& accountPin,
                               double rate,
                               double minBal)
    : Account(accNo, name, bal, accountPin),
      interestRate(rate),
      minimumBalance(minBal) {}

void SavingsAccount::deposit(double amount) {
    if (amount <= 0) {
        addTransaction("Deposit rejected (invalid amount)");
        return;
    }
    balance += amount;
    addTransaction("Deposited $" + formatMoney(amount), amount);
}

void SavingsAccount::withdraw(double amount) {
    if (amount <= 0) {
        addTransaction("Withdrawal rejected (invalid amount)");
        return;
    }

    if (balance - amount >= minimumBalance) {
        balance -= amount;
        addTransaction("Withdrew $" + formatMoney(amount), amount);
    } else {
        addTransaction("Withdrawal rejected (Min balance)");
    }
}

double SavingsAccount::calculateInterest() {
    double interest = balance * interestRate / 100.0 / 12.0;
    if (interest > 0) {
        balance += interest;
        totalInterestPaid += interest;
        addTransaction("Interest credited", interest);
    }
    return interest;
}

void SavingsAccount::applyMonthlyFees() {
    if (balance < minimumBalance) {
        double fee = 10.0;
        balance -= fee;
        totalBankProfit += fee;
        addTransaction("Monthly fee $10", fee);
    }
}

string SavingsAccount::getAccountType() const {
    return "Savings Account";
}

void SavingsAccount::save(ostream& out) const {
    out << "Savings|"
        << accountNumber << '|'
        << accountHolderName << '|'
        << formatMoney(balance) << '|'
        << pin << '|'
        << interestRate << '|'
        << minimumBalance << '\n';
}

void SavingsAccount::displayStatement() const {
    Account::displayStatement();
    cout << "Account Type: " << getAccountType() << '\n';
    cout << "Interest Rate: " << interestRate << "%\n";
    cout << "Minimum Balance: $" << fixed << setprecision(2) << minimumBalance << '\n';
}

// ================= CHECKING =================
CheckingAccount::CheckingAccount(const string& accNo,
                                 const string& name,
                                 double bal,
                                 const string& accountPin,
                                 double limit,
                                int transactions)
    : Account(accNo, name, bal, accountPin),
      overdraftLimit(limit),
      transactionsThisMonth(transactions) {}

void CheckingAccount::deposit(double amount) {
    if (amount <= 0) {
        addTransaction("Deposit rejected (invalid amount)");
        return;
    }

    balance += amount;
    transactionsThisMonth++;
    addTransaction("Deposited $" + formatMoney(amount), amount);
}

void CheckingAccount::withdraw(double amount) {
    if (amount <= 0) {
        addTransaction("Withdrawal rejected (invalid amount)");
        return;
    }

    if (balance - amount >= -overdraftLimit) {
        balance -= amount;
        transactionsThisMonth++;
        addTransaction("Withdrew $" + formatMoney(amount), amount);

        if (balance < 0) {
            balance -= 35.0;
            totalBankProfit += 35.0;
            addTransaction("Overdraft fee $35", 35.0);
        }
    } else {
        addTransaction("Withdrawal rejected (Overdraft exceeded)");
    }
}

double CheckingAccount::calculateInterest() {
    return 0.0;
}

void CheckingAccount::applyMonthlyFees() {
    if (transactionsThisMonth > 10) {
        int extra = transactionsThisMonth - 10;
        double fee = extra * 2.0;
        balance -= fee;
        totalBankProfit += fee;
        addTransaction("Transaction fees $" + formatMoney(fee), fee);
    }
    transactionsThisMonth = 0;
}

string CheckingAccount::getAccountType() const {
    return "Checking Account";
}

void CheckingAccount::save(ostream& out) const {
    out << "Checking|"
        << accountNumber << '|'
        << accountHolderName << '|'
        << formatMoney(balance) << '|'
        << pin << '|'
        << overdraftLimit << '|'
        << transactionsThisMonth << '\n';
}

void CheckingAccount::displayStatement() const {
    Account::displayStatement();
    cout << "Account Type: " << getAccountType() << '\n';
    cout << "Overdraft Limit: $" << fixed << setprecision(2) << overdraftLimit << '\n';
    cout << "Transactions This Month: " << transactionsThisMonth << '\n';
}

// ================= PREMIUM =================
PremiumAccount::PremiumAccount(const string& accNo,
                               const string& name,
                               double bal,
                               const string& accountPin,
                               double rate,
                               double minBal,
                               double cashback)
    : SavingsAccount(accNo, name, bal, accountPin, rate, minBal),
      cashbackRate(cashback) {}

void PremiumAccount::deposit(double amount) {
    if (amount <= 0) {
        addTransaction("Deposit rejected (invalid amount)");
        return;
    }

    double cashback = amount * cashbackRate / 100.0;
    balance += amount + cashback;
    addTransaction("Deposited $" + formatMoney(amount) +
                   " + Cashback $" + formatMoney(cashback),
                   amount + cashback);
}

double PremiumAccount::calculateInterest() {
    double baseInterest = SavingsAccount::calculateInterest();

    double bonus = baseInterest * 0.02;
    if (bonus > 0) {
        balance += bonus;
        totalInterestPaid += bonus;
        addTransaction("Bonus interest $" + formatMoney(bonus), bonus);
    }

    return baseInterest + bonus;
}

void PremiumAccount::applyMonthlyFees() {
    // waived
}

string PremiumAccount::getAccountType() const {
    return "Premium Account";
}

void PremiumAccount::save(ostream& out) const {
    out << "Premium|"
        << accountNumber << '|'
        << accountHolderName << '|'
        << formatMoney(balance) << '|'
        << pin << '|'
        << interestRate << '|'
        << minimumBalance << '|'
        << cashbackRate << '\n';
}

void PremiumAccount::displayStatement() const {
    SavingsAccount::displayStatement();
    cout << "Premium perks active.\n";
    cout << "Cashback Rate: " << cashbackRate << "%\n";
}

// ================= BANK CONTROLLER =================
void Bank::createSavingsAccount(const string& accNo,
                                const string& name,
                                double bal,
                                const string& pin,
                                double rate,
                                double minBal) {
    if (findAccount(accNo)) {
        throw invalid_argument("Account number already exists.");
    }
    accounts.push_back(make_unique<SavingsAccount>(accNo, name, bal, pin, rate, minBal));
}

void Bank::createCheckingAccount(const string& accNo,
                                 const string& name,
                                 double bal,
                                 const string& pin,
                                 double limit,
                                int transactions) {
    if (findAccount(accNo)) {
        throw invalid_argument("Account number already exists.");
    }
    accounts.push_back(make_unique<CheckingAccount>(accNo, name, bal, pin, limit));
}

void Bank::createPremiumAccount(const string& accNo,
                                const string& name,
                                double bal,
                                const string& pin,
                                double rate,
                                double minBal,
                                double cashback) {
    if (findAccount(accNo)) {
        throw invalid_argument("Account number already exists.");
    }
    accounts.push_back(make_unique<PremiumAccount>(accNo, name, bal, pin, rate, minBal, cashback));
}

Account* Bank::findAccount(const string& accNo) {
    for (auto& acc : accounts) {
        if (acc->getAccountNumber() == accNo) {
            return acc.get();
        }
    }
    return nullptr;
}

const Account* Bank::findAccount(const string& accNo) const {
    for (const auto& acc : accounts) {
        if (acc->getAccountNumber() == accNo) {
            return acc.get();
        }
    }
    return nullptr;
}

bool Bank::authenticate(const string& accNo, const string& pin) const {
    const Account* acc = findAccount(accNo);
    return acc && acc->verifyPin(pin);
}

bool Bank::changeAccountPin(const string& accNo,
                            const string& oldPin,
                            const string& newPin) {
    Account* acc = findAccount(accNo);
    if (!acc) {
        return false;
    }

    try {
        acc->changePin(oldPin, newPin);
        return true;
    } catch (...) {
        return false;
    }
}

bool Bank::transferFunds(const string& fromAcc,
                         const string& toAcc,
                         double amount) {
    if (amount <= 0) return false;
    if (fromAcc == toAcc) return false;

    Account* from = findAccount(fromAcc);
    Account* to = findAccount(toAcc);

    if (!from || !to) return false;

    double before = from->getBalance();
    from->withdraw(amount);

    if (from->getBalance() == before) {
        return false;  // withdrawal rejected
    }

    to->deposit(amount);
    return true;
}

void Bank::applyMonthlyProcessing() {
    for (auto& acc : accounts) {
        acc->calculateInterest();
        acc->applyMonthlyFees();
    }
}

void Bank::displayAllAccounts() const {
    if (accounts.empty()) {
        cout << "\nNo accounts available.\n";
        return;
    }

    for (const auto& acc : accounts) {
        acc->displayStatement();
    }
}

void Bank::showAnalytics() const {
    cout << "\n========== BANK ANALYTICS ==========\n";
    cout << "Total Accounts: " << accounts.size() << '\n';

    int savingsCount = 0;
    int checkingCount = 0;
    int premiumCount = 0;
    double totalBalance = 0.0;
    const Account* highest = nullptr;
    const Account* lowest = nullptr;

    for (const auto& acc : accounts) {
        const string type = acc->getAccountType();

        if (type == "Savings Account") savingsCount++;
        else if (type == "Checking Account") checkingCount++;
        else if (type == "Premium Account") premiumCount++;

        totalBalance += acc->getBalance();

        if (!highest || acc->getBalance() > highest->getBalance()) {
            highest = acc.get();
        }
        if (!lowest || acc->getBalance() < lowest->getBalance()) {
            lowest = acc.get();
        }
    }

    cout << "Savings Accounts: " << savingsCount << '\n';
    cout << "Checking Accounts: " << checkingCount << '\n';
    cout << "Premium Accounts: " << premiumCount << '\n';
    cout << "Total Balance Across Bank: $" << fixed << setprecision(2) << totalBalance << '\n';
    cout << "Total Bank Profit: $" << fixed << setprecision(2) << Account::totalBankProfit << '\n';
    cout << "Total Interest Paid: $" << fixed << setprecision(2) << Account::totalInterestPaid << '\n';

    if (highest) {
        cout << "Highest Balance Holder: " << highest->getHolderName()
             << " (" << highest->getAccountNumber() << ")"
             << " - $" << fixed << setprecision(2) << highest->getBalance() << '\n';
    }

    if (lowest) {
        cout << "Lowest Balance Holder: " << lowest->getHolderName()
             << " (" << lowest->getAccountNumber() << ")"
             << " - $" << fixed << setprecision(2) << lowest->getBalance() << '\n';
    }
}

void Bank::saveAccounts(const string& filename) const {
    ofstream out(filename);
    if (!out) {
        throw runtime_error("Unable to open file for saving.");
    }

    out << accounts.size() << '\n';
    for (const auto& acc : accounts) {
        acc->save(out);
    }
}

void Bank::loadAccounts(const string& filename) {
    ifstream in(filename);
    if (!in) {
        return; // No saved data yet
    }

    accounts.clear();

    string line;
    size_t expectedCount = 0;

    if (!getline(in, line)) {
        return;
    }

    {
        int count = 0;
        if (parseInt(line, count) && count >= 0) {
            expectedCount = static_cast<size_t>(count);
        } else {
            expectedCount = numeric_limits<size_t>::max();
            in.clear();
            in.seekg(0);
        }
    }

    size_t loaded = 0;
    while (getline(in, line)) {
        if (line.empty()) continue;

        vector<string> parts = split(line, '|');
        if (parts.size() < 5) continue;

        const string& type = parts[0];
        const string& accNo = parts[1];
        const string& name = parts[2];

        double bal = 0.0;
        if (!parseDouble(parts[3], bal)) continue;

        const string& pin = parts[4];

        try {
            if (type == "Savings") {
                if (parts.size() < 7) continue;
                double rate = 3.5, minBal = 1000.0;
                parseDouble(parts[5], rate);
                parseDouble(parts[6], minBal);
                accounts.push_back(make_unique<SavingsAccount>(accNo, name, bal, pin, rate, minBal));
            } else if (type == "Checking") {
                if (parts.size() < 7) continue;
                double limit = 500.0;
                int tx = 0;
                parseDouble(parts[5], limit);
                parseInt(parts[6], tx);
                accounts.push_back(make_unique<CheckingAccount>(accNo, name, bal, pin, limit));
            } else if (type == "Premium") {
                if (parts.size() < 8) continue;
                double rate = 3.5, minBal = 10000.0, cashback = 1.5;
                parseDouble(parts[5], rate);
                parseDouble(parts[6], minBal);
                parseDouble(parts[7], cashback);
                accounts.push_back(make_unique<PremiumAccount>(accNo, name, bal, pin, rate, minBal, cashback));
            }
        } catch (...) {
            // Skip malformed record
        }

        loaded++;
        if (loaded >= expectedCount) {
            break;
        }
    }
}

size_t Bank::accountCount() const {
    return accounts.size();
}
