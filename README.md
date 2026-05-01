# Bank Account System

A C++ Object-Oriented Programming project built for **CSCI 311** (Spring 2026) at Delaware State University.

## Overview

This project implements a bank account management system demonstrating core OOP concepts in C++: inheritance, polymorphism, dynamic memory management, operator overloading, and file I/O.

## Features

- Abstract base class (`Account`) with three derived classes: `SavingsAccount`, `CheckingAccount`, `LoanAccount`
- Polymorphism through virtual methods and base-class pointers
- Dynamic memory management in the `Bank` manager class
- Non-inheritance relationship (`Transaction` holds an `Account*`)
- Operator overloading (`operator<<`, `operator==`)
- File persistence (save/load accounts to disk)
- Safe downcasting via `dynamic_cast`
- Recursive compound interest calculation

## Project Structure

- `Account.h` / `Account.cpp` — Base class plus three derived classes
- `Transaction.h` / `Transaction.cpp` — Non-inheritance class with operator
- `Bank.h` / `Bank.cpp` — Dynamic memory manager
- `main.cpp` — Demo of all features
- `CMakeLists.txt` — Build configuration

## Build & Run

Requires a C++17 compiler and CMake. Open the project in **CLion** and click the green Run button, or build from the command line:

    mkdir build && cd build
    cmake ..
    make
    ./BankAccountSystem

## Concepts Demonstrated

| Concept | Location |
|---|---|
| Inheritance | Three classes derive from `Account` |
| Virtual methods | `display()` and `getInterest()` |
| Static class data | `Account::totalAccounts` |
| Const class data | `const int accountID` |
| Dynamic memory | `new`/`delete` in `Bank` |
| Static array | `ACCOUNT_TYPES[3]` in `main.cpp` |
| Recursion | `compoundInterest()` |
| File streams | `Bank::saveToFile` / `loadFromFile` |
| Enumerations | `enum AccountType` |
| Typecasting | `dynamic_cast` in `Bank::saveToFile` |

## Author

Tolu Adeola — CSCI 311, Spring 2026
