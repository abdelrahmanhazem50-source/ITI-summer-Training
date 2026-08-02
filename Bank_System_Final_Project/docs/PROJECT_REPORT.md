# Bank System Project Report

## 1. Project idea

The project is a small console-based bank system. It stores different account types and lets the user create accounts, deposit, withdraw, transfer money, display accounts, and search by owner name. Account information is loaded from a file at startup and saved again after any change.

## 2. Simple class diagram

```text
                    +---------------------------+
                    |       Account             |
                    |       (abstract)          |
                    +---------------------------+
                    | - id: string              |
                    | - ownerName: string       |
                    | - balance: double         |
                    +---------------------------+
                    | + deposit()               |
                    | + withdraw()              |
                    | + getType() = 0           |
                    | + canWithdraw() = 0       |
                    +-------------+-------------+
                                  |
                    +-------------+-------------+
                    |                           |
        +-----------v-----------+   +-----------v------------+
        | SavingsAccount        |   | CheckingAccount         |
        +-----------------------+   +--------------------------+
        | - minimumBalance      |   | - overdraftLimit         |
        +-----------------------+   +--------------------------+
        | + canWithdraw()       |   | + canWithdraw()          |
        | + getType()           |   | + getType()              |
        +-----------------------+   +--------------------------+

                    +---------------------------+
                    |          Bank             |
                    +---------------------------+
                    | - vector<shared_ptr<...>> |
                    | - accountsFile            |
                    | - transactionsFile        |
                    +---------------------------+
                    | + createAccount...()      |
                    | + deposit()               |
                    | + withdraw()              |
                    | + transfer()              |
                    | + load/saveAccounts()     |
                    +---------------------------+
```

## 3. How OOP is used

**Encapsulation:** Account data such as ID, owner name, and balance is kept inside the classes. The balance is changed through deposit and withdraw functions instead of being changed directly from `main`.

**Inheritance:** `SavingsAccount` and `CheckingAccount` inherit common information and behavior from `Account`.

**Abstraction:** `Account` is an abstract class because it contains pure virtual functions such as `getType()` and `canWithdraw()`.

**Polymorphism:** The `Bank` class stores all account types inside one `std::vector<std::shared_ptr<Account>>`. Virtual functions choose the correct withdrawal rule for each real account type.

## 4. Modern C++ and STL

The project uses `std::shared_ptr` to manage account objects. It also uses `std::vector` to store them and `std::find_if` to locate accounts or detect duplicate IDs. Strings are used for IDs, owner names, file lines, and menu input.

## 5. File structure

Header files are placed in the `include` folder and source files are placed in `src`. The `data/accounts.txt` file stores enough values to rebuild Savings and Checking objects. `data/transactions.txt` is opened in append mode so old transactions are not removed.

An account line is saved as:

```text
Savings|S1001|Ahmed Hassan|5000.00|500.00
```

A transaction line is saved as:

```text
2026-07-30 10:20:11|S1001|C1002|300.00|Transfer completed
```

## 6. Handled exception scenarios

1. **Invalid amounts:** Depositing, withdrawing, or transferring zero or a negative amount throws an exception.
2. **Account not found:** Trying to use an ID that does not exist gives an error instead of crashing.
3. **Duplicate ID:** The program rejects a new account if another account already has the same ID.
4. **Invalid withdrawal:** A Savings account cannot go below its minimum balance, and a Checking account cannot exceed its overdraft limit.
5. **Same-account transfer:** The source and destination IDs cannot be identical.
6. **Wrong keyboard input:** Menu and money inputs are read in loops, so entering letters where a number is expected does not stop the program.

## 7. Conclusion

The program meets the main required operations and keeps `main.cpp` focused on input and menu handling. The `Bank` class contains the actual banking operations, while the account classes contain the account-specific rules.
