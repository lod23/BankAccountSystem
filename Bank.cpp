//
// Created by home on 2026-04-23.
//

#include "Bank.h"
#include <iostream>
using namespace std;

Bank::Bank(int cap)
    : accountCount(0), accountCapacity(cap),
      transCount(0), transCap(cap) {
    accounts = new Account*[accountCapacity];
    transactions = new Transaction[transCap];
    cout << "Bank created with capacity " << cap << endl;
}

Bank::~Bank() {
    cout << "Bank closing — cleaning up memory..." << endl;
    for (int i = 0; i < accountCount; i++) {
        delete accounts[i];
    }
    delete[] accounts;
    delete[] transactions;
    cout << "Bank cleanup complete." << endl;
}

void Bank::addAccount(Account* a) {
    if (accountCount >= accountCapacity) {
        cout << "Bank is full — cannot add account." << endl;
        delete a;
        return;
    }
    accounts[accountCount++] = a;
    cout << "Added account #" << a->getID() << endl;
}

bool Bank::removeAccount(int id) {
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i]->getID() == id) {
            delete accounts[i];
            for (int j = i; j < accountCount - 1; j++) {
                accounts[j] = accounts[j + 1];
            }
            accountCount--;
            cout << "Removed account #" << id << endl;
            return true;
        }
    }
    cout << "Account #" << id << " not found." << endl;
    return false;
}

Account* Bank::findAccount(int id) {
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i]->getID() == id) return accounts[i];
    }
    return nullptr;
}

void Bank::displayAll() const {
    cout << "===== Bank Accounts (" << accountCount << ") =====" << endl;
    for (int i = 0; i < accountCount; i++) {
        accounts[i]->display();
    }
    cout << "===================================" << endl;
}

void Bank::saveToFile(const string& filename) const {
    ofstream outFile(filename);
    if (!outFile) {
        cout << "Error: could not open " << filename << " for writing." << endl;
        return;
    }
    outFile << accountCount << endl;
    for (int i = 0; i < accountCount; i++) {
        if (SavingsAccount* s = dynamic_cast<SavingsAccount*>(accounts[i])) {
            outFile << SAVINGS << " " << s->getID() << " " << s->getBalance() << endl;
        } else if (CheckingAccount* c = dynamic_cast<CheckingAccount*>(accounts[i])) {
            outFile << CHECKING << " " << c->getID() << " " << c->getBalance() << endl;
        } else if (LoanAccount* l = dynamic_cast<LoanAccount*>(accounts[i])) {
            outFile << LOAN << " " << l->getID() << " " << l->getBalance() << endl;
        }
    }
    outFile.close();
    cout << "Saved " << accountCount << " accounts to " << filename << endl;
}

void Bank::loadFromFile(const string& filename) {
    ifstream inFile(filename);
    if (!inFile) {
        cout << "Error: could not open " << filename << " for reading." << endl;
        return;
    }
    int count;
    inFile >> count;
    for (int i = 0; i < count; i++) {
        int typeCode, id;
        double balance;
        inFile >> typeCode >> id >> balance;
        AccountType type = static_cast<AccountType>(typeCode);
        if (type == SAVINGS) {
            addAccount(new SavingsAccount(id, balance, 0.04));
        } else if (type == CHECKING) {
            addAccount(new CheckingAccount(id, balance, 200.0));
        } else if (type == LOAN) {
            addAccount(new LoanAccount(id, balance, 0.07));
        }
    }
    inFile.close();
    cout << "Loaded " << count << " accounts from " << filename << endl;
}