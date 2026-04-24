//
// Created by home on 2026-04-23.
//
#include "Transaction.h"
#include <iomanip>

Transaction::Transaction() : account(nullptr), amount(0.0), type(""), date("") {}

Transaction::Transaction(Account* acc, double amt, string t, string d)
    : account(acc), amount(amt), type(t), date(d) {}

Transaction::~Transaction() {}

Account* Transaction::getAccount() const { return account; }

ostream& operator<<(ostream& out, const Transaction& t) {
    out << fixed << setprecision(2);
    out << "Transaction [" << t.date << "] "
        << t.type << " of $" << t.amount
        << " on Account #" << t.account->getID();
    return out;
}