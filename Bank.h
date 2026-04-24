//
// Created by home on 2026-04-23.
//

#ifndef BANK_H
#define BANK_H

#include <string>
#include <fstream>
#include "Account.h"
#include "Transaction.h"

// Enum declared here so Bank.cpp can use it
enum AccountType { SAVINGS, CHECKING, LOAN };

class Bank {
private:
    Account** accounts;
    int accountCount;
    int accountCapacity;
    Transaction* transactions;
    int transCount;
    int transCap;
public:
    Bank(int cap = 10);
    ~Bank();
    void addAccount(Account* a);
    bool removeAccount(int id);
    Account* findAccount(int id);
    void displayAll() const;
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};

#endif