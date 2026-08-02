# C++ Final Project Requirements: Bank System

## 1) Project Goal
Build a console-based Bank System in C++ that demonstrates object-oriented programming and modern C++ practices.

## 2) Mandatory Technical Requirements
Your project must include all of the following:

1. OOP principles
- Encapsulation
- Inheritance
- Polymorphism
- Abstraction (at least one abstract base class)

2. Modern C++ concepts
- Smart pointers (`std::shared_ptr` or `std::unique_ptr`)
- Use of STL algorithms where reasonable (example: `std::find_if`)
- Clear class-based architecture (no monolithic `main`)

3. STL containers and data types
- `std::vector` to store account objects
- `std::string` for names, IDs, and textual operations

4. File handling
- Save system data to files
- Load system data from files at startup
- Append transaction history/logs to a file

5. Exception handling
- Use `try/catch` blocks
- Validate invalid input and invalid operations gracefully

## 3) Functional Requirements
Your Bank System must support at least these operations:

1. Create account
- Create at least two account types (example: Savings and Checking)
- Each account has unique ID, owner name, and balance

2. Deposit money
- Add money to an account
- Reject non-positive amounts

3. Withdraw money
- Remove money from an account
- Prevent overdraft unless your rules explicitly allow it

4. Transfer money
- Transfer from one account to another
- Prevent transfer to the same account

5. Display accounts
- Show all accounts with key details (ID, owner, type, balance)

## 4) OOP Design Constraints
1. Use an abstract base class `Account` with virtual functions.
2. Implement at least two derived classes (example: `SavingsAccount`, `CheckingAccount`).
3. Use polymorphism when storing and processing accounts.
4. Keep business logic in dedicated classes (example: `Bank` service class), not in `main`.

## 5) Input/Output and UX Requirements
1. Provide a menu-driven CLI.
2. Handle invalid input without crashing.
3. Show clear success/error messages.
4. Save data before program exit.

## 6) File Format Requirements
1. Accounts file must persist enough data to recreate all account objects.
2. Transaction log must include at least:
- Timestamp
- Source account
- Destination account or operation type
- Amount
- Description

## 7) Code Quality Requirements
1. Follow readable naming conventions.
2. Split code into header and source files.
3. Keep functions focused and small where possible.
4. Add concise comments only where logic is not obvious.

## 8) Deliverables
Students must submit:

1. Full source code project folder.
2. Build instructions (in README).
3. Sample input data files.
4. Short report (1-2 pages) including:
- Class diagram (simple UML is enough)
- How OOP concepts are applied
- How files are structured
- At least 3 handled exception scenarios

## 9) Suggested Bonus Features (Optional)
1. Authentication (Admin/User roles)
2. Account search by ID or owner

## 10) Evaluation Rubric (100 points)
1. OOP implementation quality: 25
2. Correct functionality: 25
3. Modern C++ usage: 15
4. File handling and persistence: 15
5. Exception handling and validation: 10
6. Code organization and readability: 10

## 11) Minimum Acceptance Checklist
Before submission, verify:

1. Project compiles successfully.

2. Accounts are loaded from file at startup.

3. Accounts are saved correctly after changes.

4. Deposit/withdraw/transfer behave correctly.

5. ##### Invalid input does not crash the program.

8. `std::vector`, `std::string`, and smart pointers are used.
