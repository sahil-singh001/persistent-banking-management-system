#ifndef BANK_H
#define BANK_H

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include <iomanip>

using namespace std;

struct Transaction {
    string timestamp;
    string description;
    double amount;

    Transaction(const string& ts = "",
                const string& desc = "",
                double amt = 0.0)
        : timestamp(ts), description(desc), amount(amt) {}
};

// ================= ABSTRACT BASE CLASS =================
class Account {
protected:
    string accountNumber;
    string accountHolderName;
    double balance;
    string pin;
    vector<Transaction> transactionHistory;

    void addTransaction(const string& description, double amount = 0.0);
    string currentTimestamp() const;

public:
    static double totalBankProfit;
    static double totalInterestPaid;

    Account(const string& accNo,
            const string& name,
            double bal,
            const string& accountPin = "0000");

    virtual void deposit(double amount) = 0;
    virtual void withdraw(double amount) = 0;
    virtual double calculateInterest() = 0;
    virtual void applyMonthlyFees() = 0;
    virtual string getAccountType() const = 0;
    virtual void save(ostream& out) const = 0;

    virtual void displayStatement() const;

    const string& getAccountNumber() const;
    const string& getHolderName() const;
    double getBalance() const;
    const vector<Transaction>& getTransactionHistory() const;

    bool verifyPin(const string& enteredPin) const;
    void changePin(const string& oldPin, const string& newPin);

    void recordTransaction(const string& description, double amount = 0.0);
    void restoreTransaction(const Transaction& t);

    virtual ~Account();
};

// ================= SAVINGS =================
class SavingsAccount : public Account {
protected:
    double interestRate;
    double minimumBalance;

public:
    SavingsAccount(const string& accNo,
                   const string& name,
                   double bal,
                   const string& accountPin = "0000",
                   double rate = 3.5,
                   double minBal = 1000);

    void deposit(double amount) override;
    void withdraw(double amount) override;
    double calculateInterest() override;
    void applyMonthlyFees() override;
    string getAccountType() const override;
    void save(ostream& out) const override;
    void displayStatement() const override;
};

// ================= CHECKING =================
class CheckingAccount : public Account {
private:
    double overdraftLimit;
    int transactionsThisMonth;

public:
    CheckingAccount(const string& accNo,
                    const string& name,
                    double bal,
                    const string& accountPin = "0000",
                    double limit = 500,
                    int transactions = 0);

    void deposit(double amount) override;
    void withdraw(double amount) override;
    double calculateInterest() override;
    void applyMonthlyFees() override;
    string getAccountType() const override;
    void save(ostream& out) const override;
    void displayStatement() const override;
};

// ================= PREMIUM =================
class PremiumAccount : public SavingsAccount {
private:
    double cashbackRate;

public:
    PremiumAccount(const string& accNo,
                   const string& name,
                   double bal,
                   const string& accountPin = "0000",
                   double rate = 3.5,
                   double minBal = 10000,
                   double cashback = 1.5);

    void deposit(double amount) override;
    double calculateInterest() override;
    void applyMonthlyFees() override;
    string getAccountType() const override;
    void save(ostream& out) const override;
    void displayStatement() const override;
};

// ================= BANK CONTROLLER =================
class Bank {
private:
    vector<unique_ptr<Account>> accounts;

public:
    Bank() = default;

    void createSavingsAccount(const string& accNo,
                              const string& name,
                              double bal,
                              const string& pin,
                              double rate = 3.5,
                              double minBal = 1000);

    void createCheckingAccount(const string& accNo,
                               const string& name,
                               double bal,
                               const string& pin,
                               double limit = 500,
                               int transactions = 0);

    void createPremiumAccount(const string& accNo,
                              const string& name,
                              double bal,
                              const string& pin,
                              double rate = 3.5,
                              double minBal = 10000,
                              double cashback = 1.5);

    Account* findAccount(const string& accNo);
    const Account* findAccount(const string& accNo) const;

    bool authenticate(const string& accNo,
                      const string& pin) const;

    bool changeAccountPin(const string& accNo,
                          const string& oldPin,
                          const string& newPin);

    bool transferFunds(const string& fromAcc,
                       const string& toAcc,
                       double amount);

    void applyMonthlyProcessing();
    void displayAllAccounts() const;
    void showAnalytics() const;

    void saveAccounts(const string& filename) const;
    void loadAccounts(const string& filename);

    size_t accountCount() const;
};

#endif
