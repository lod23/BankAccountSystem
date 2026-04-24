//
// BankAccountSystem — Final Project
// Demonstrates every required OOP concept
//

#include <iostream>
#include <iomanip>
#include <string>
#include "Account.h"
#include "Transaction.h"
#include "Bank.h"
using namespace std;


// Static array — fixed size, known at compile time

const string ACCOUNT_TYPES[3] = {"Savings", "Checking", "Loan"};


// Outside function #1 — with default argument

void printReport(Account* acc, int days = 30) {
    cout << "----- Account Report -----" << endl;
    acc->display();
    cout << fixed << setprecision(2);
    cout << "Projected interest over " << days << " days: $"
         << (acc->getInterest() * days / 365.0) << endl;
    cout << "--------------------------" << endl;
}


// Outside function #2 — recursive
double compoundInterest(double principal, double rate, int years) {
    if (years == 0) return principal;                       // base case
    return compoundInterest(principal * (1 + rate), rate, years - 1);
}


// Helper: visual section divider for the demo output
void section(const string& title) {
    cout << endl;
    cout << "================================================" << endl;
    cout << "  " << title << endl;
    cout << "================================================" << endl;
}


// MAIN — Demonstration of every project requirement
int main() {
    cout << "BANK ACCOUNT SYSTEM — CSCI 311 Final Project" << endl;
    cout << "Demonstrating all OOP requirements" << endl;


    // 1. Constructors + initializer lists (3 derived classes)
    section("1. Constructors & Inheritance");

    SavingsAccount  s1(101, 1000.00, 0.04);
    CheckingAccount c1(102, 500.00, 200.00);
    LoanAccount     l1(103, 5000.00, 0.07);

    s1.display();
    c1.display();
    l1.display();


    // 2. Virtual methods & polymorphism through base pointer
    section("2. Virtual Methods & Polymorphism");

    Account* ptr = &l1;                  // base-class pointer to derived
    cout << "Calling display() through Account* pointer:" << endl;
    ptr->display();                      // calls LoanAccount::display()
    cout << "Interest via polymorphism: $" << ptr->getInterest() << endl;


    // 3. Default copy constructor (compiler-generated)
    section("3. Default Copy Constructor");

    SavingsAccount s2(s1);               // copy-construct syntax
    SavingsAccount s3 = s1;              // assignment syntax (also copy ctor)
    cout << "Original:" << endl;  s1.display();
    cout << "Copy 1:  " << endl;  s2.display();
    cout << "Copy 2:  " << endl;  s3.display();


    // 4. Static class data
    section("4. Static Class Data");

    cout << "Total accounts currently alive: "
         << Account::getTotalAccounts() << endl;


    // 5. Non-inheritance class + operator overloading
    section("5. Transaction Class & operator<<");

    Transaction t1(&s1, 200.00, "deposit",    "2026-04-23");
    Transaction t2(&c1,  50.00, "withdrawal", "2026-04-23");
    Transaction t3(&l1, 100.00, "payment",    "2026-04-23");

    cout << t1 << endl;                  // operator<< overload
    cout << t2 << endl;
    cout << t3 << endl;

    // operator== on Account
    SavingsAccount sDup(101, 999.99, 0.05);
    cout << endl;
    cout << "Compare s1 to sDup (same ID):   "
         << ((s1 == sDup) ? "equal" : "not equal") << endl;
    cout << "Compare s1 to c1 (different ID): "
         << ((s1 == c1)   ? "equal" : "not equal") << endl;


    // 6. Dynamic memory + Bank manager class
    section("6. Bank with Dynamic Memory");

    Bank bank(10);                       // default argument available
    bank.addAccount(new SavingsAccount (201, 1500.00, 0.035));
    bank.addAccount(new CheckingAccount(202,  800.00, 300.00));
    bank.addAccount(new LoanAccount    (203, 7500.00, 0.065));
    bank.addAccount(new SavingsAccount (204, 3200.00, 0.045));
    cout << endl;
    bank.displayAll();


    // 7. Outside functions — default arg & recursion
    section("7. Outside Functions (Default Arg & Recursion)");

    cout << ">> printReport with default days (30):" << endl;
    printReport(bank.findAccount(201));

    cout << endl << ">> printReport with explicit days (365):" << endl;
    printReport(bank.findAccount(203), 365);

    cout << endl;
    cout << fixed << setprecision(2);
    cout << ">> Recursive compoundInterest on $1000 at 5%:" << endl;
    cout << "   1 year  = $" << compoundInterest(1000.00, 0.05,  1) << endl;
    cout << "   5 years = $" << compoundInterest(1000.00, 0.05,  5) << endl;
    cout << "  10 years = $" << compoundInterest(1000.00, 0.05, 10) << endl;


    // 8. Typecasting (dynamic_cast)
    section("8. Typecasting with dynamic_cast");

    Account* generic = bank.findAccount(201);

    if (SavingsAccount* asSavings = dynamic_cast<SavingsAccount*>(generic)) {
        cout << "Account 201 successfully cast to SavingsAccount." << endl;
        cout << "Annual interest: $" << asSavings->getInterest() << endl;
    }

    if (LoanAccount* asLoan = dynamic_cast<LoanAccount*>(generic)) {
        cout << "Would be a LoanAccount (shouldn't print)" << endl;
    } else {
        cout << "Account 201 is NOT a LoanAccount — dynamic_cast returned null "
             << "(as expected)." << endl;
    }


    // 9. Static and dynamic arrays — both in use
    section("9. Static & Dynamic Arrays");

    cout << "Static array ACCOUNT_TYPES[3]:" << endl;
    for (int i = 0; i < 3; i++) {
        cout << "  [" << i << "] " << ACCOUNT_TYPES[i] << endl;
    }
    cout << endl;
    cout << "Dynamic array (Bank::accounts) currently holds "
         << Account::getTotalAccounts() - 5 << " bank-managed accounts." << endl;
    cout << "(The other 5 are stack-allocated s1, c1, l1, s2, s3.)" << endl;


    // 10. File streams — save and load
    section("10. File Streams (ofstream / ifstream)");

    bank.saveToFile("accounts.txt");
    cout << endl;

    Bank restoredBank(10);
    cout << endl;
    restoredBank.loadFromFile("accounts.txt");

    cout << endl << ">> Restored bank contents:" << endl;
    restoredBank.displayAll();


    // End — destructors run here, in reverse order of creation
    section("End of main — destructors fire below");

    return 0;
}