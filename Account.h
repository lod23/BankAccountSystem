//
// Created by home on 2026-04-23.
//

#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// ---------- Abstract base class ----------
class Account {
private:
    static int totalAccounts;
    const int accountID;
    double balance;
public:
    Account(int id, double bal);
    virtual ~Account();

    virtual void display() const = 0;
    virtual double getInterest() const = 0;

    static int getTotalAccounts();
    double getBalance() const;
    void setBalance(double b);
    int getID() const;
};

// ---------- SavingsAccount ----------
class SavingsAccount : public Account {
private:
    double interestRate;
public:
    SavingsAccount(int id, double bal, double rate);
    ~SavingsAccount();
    void display() const override;
    double getInterest() const override;
};

// ---------- CheckingAccount ----------
class CheckingAccount : public Account {
private:
    double overdraftLimit;
public:
    CheckingAccount(int id, double bal, double limit);
    ~CheckingAccount();
    void display() const override;
    double getInterest() const override;
};

// ---------- LoanAccount ----------
class LoanAccount : public Account {
private:
    double loanRate;
public:
    LoanAccount(int id, double bal, double rate);
    ~LoanAccount();
    void display() const override;
    double getInterest() const override;
};

// operator== on Account (declared here, defined in Account.cpp)
bool operator==(const Account& a, const Account& b);

#endif
