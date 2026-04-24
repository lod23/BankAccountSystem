//
// Created by home on 2026-04-23.
//

#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <iostream>
#include <string>
#include "Account.h"
using namespace std;

class Transaction {
private:
    Account* account;
    double amount;
    string type;
    string date;
public:
    Transaction();
    Transaction(Account* acc, double amt, string t, string d);
    ~Transaction();
    Account* getAccount() const;
    friend ostream& operator<<(ostream& out, const Transaction& t);
};

#endif