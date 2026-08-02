# Bank System Final Project

This is a console bank system written in C++. I made it to practice OOP, smart pointers, STL containers, file handling, and exception handling.

## Main features

- Create Savings and Checking accounts
- Deposit and withdraw money
- Transfer money between two accounts
- Display all saved accounts
- Search for an account using part of the owner's name
- Save accounts to a text file
- Load accounts automatically when the program starts
- Record all transactions in a log file

## Account rules

- A Savings account cannot go below its minimum balance.
- A Checking account can use an overdraft amount up to its selected limit.
- Deposits, withdrawals, and transfers must use positive amounts.

## Folder structure

```text
Bank_System_Final_Project/
├── include/
│   ├── Account.h
│   ├── Bank.h
│   ├── CheckingAccount.h
│   └── SavingsAccount.h
├── src/
│   ├── Account.cpp
│   ├── Bank.cpp
│   ├── CheckingAccount.cpp
│   ├── SavingsAccount.cpp
│   └── main.cpp
├── data/
│   ├── accounts.txt
│   └── transactions.txt
├── docs/
│   └── PROJECT_REPORT.md
├── build.sh
└── README.md
```

## How to build on Ubuntu

Open the terminal inside the project folder, then run:

```bash
chmod +x build.sh
./build.sh
```

Run the program with:

```bash
./build/bank_system
```

Another option is to compile directly:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o bank_system
./bank_system
```

## Data file format

Each account is saved on one line:

```text
Type|ID|Owner|Balance|RuleValue
```

For Savings accounts, `RuleValue` means minimum balance. For Checking accounts, it means overdraft limit.

The transaction file uses:

```text
Timestamp|Source|DestinationOrOperation|Amount|Description
```

## Notes

The program should be run from the main project folder because it uses the relative paths `data/accounts.txt` and `data/transactions.txt`.
