cmake_minimum_required(VERSION 4.0)
project(BankAccountSystem)

set(CMAKE_CXX_STANDARD 17)

add_executable(BankAccountSystem main.cpp
        Account.h
        Transaction.h
        Bank.h
        Account.cpp
        Transaction.cpp
        Bank.cpp)
