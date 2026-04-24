//
// Created by home on 2026-04-23.
//

#include "Account.h"

// Static member definition
int Account::totalAccounts = 0;

// ---------- Account ----------
Account::Account(int id, double bal) : accountID(id), balance(bal) {
    totalAccounts++;
}
Account::~Account() { totalAccounts--; }

int Account::getTotalAccounts() { return totalAccounts; }
double Account::getBalance() const { return balance; }
void Account::setBalance(double b) { balance = b; }
int Account::getID() const { return accountID; }

// ---------- SavingsAccount ----------
SavingsAccount::SavingsAccount(int id, double bal, double rate)
    : Account(id, bal), interestRate(rate) {}

SavingsAccount::~SavingsAccount() {
    cout << "Destroying SavingsAccount #" << getID() << endl;
}

void SavingsAccount::display() const {
    cout << fixed << setprecision(2);
    cout << "[Savings]  ID: " << getID()
         << " | Balance: $" << getBalance()
         << " | Rate: " << (interestRate * 100) << "%" << endl;
}

double SavingsAccount::getInterest() const {
    return getBalance() * interestRate;
}

// ---------- CheckingAccount ----------
CheckingAccount::CheckingAccount(int id, double bal, double limit)
    : Account(id, bal), overdraftLimit(limit) {}

CheckingAccount::~CheckingAccount() {
    cout << "Destroying CheckingAccount #" << getID() << endl;
}

void CheckingAccount::display() const {
    cout << fixed << setprecision(2);
    cout << "[Checking] ID: " << getID()
         << " | Balance: $" << getBalance()
         << " | Overdraft Limit: $" << overdraftLimit << endl;
}

double CheckingAccount::getInterest() const { return 0.0; }

// ---------- LoanAccount ----------
LoanAccount::LoanAccount(int id, double bal, double rate)
    : Account(id, bal), loanRate(rate) {}

LoanAccount::~LoanAccount() {
    cout << "Destroying LoanAccount #" << getID() << endl;
}

void LoanAccount::display() const {
    cout << fixed << setprecision(2);
    cout << "[Loan]     ID: " << getID()
         << " | Owed: $" << getBalance()
         << " | Loan Rate: " << (loanRate * 100) << "%" << endl;
}

double LoanAccount::getInterest() const {
    return getBalance() * loanRate;
}

// ---------- operator== ----------
bool operator==(const Account& a, const Account& b) {
    return a.getID() == b.getID();
}