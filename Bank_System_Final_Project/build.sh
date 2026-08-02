#!/bin/bash

mkdir -p build

g++ -std=c++17 -Wall -Wextra -Iinclude \
    src/main.cpp \
    src/Account.cpp \
    src/SavingsAccount.cpp \
    src/CheckingAccount.cpp \
    src/Bank.cpp \
    -o build/bank_system

if [ $? -eq 0 ]; then
    echo "Build completed. Run the program using:"
    echo "./build/bank_system"
else
    echo "Build failed. Check the compiler messages above."
fi
