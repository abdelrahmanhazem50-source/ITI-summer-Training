# Task 10 - Library Management System

This implementation follows the class structure required by the course task.
It uses introductory OOP, inheritance, abstract classes, polymorphism, and
vectors.

![Library Management System UML](library_uml.svg)

## Implemented classes

- `Borrowable`: abstract interface with `borrow_book()`, `return_book()`, and
  `check_availability()`.
- `Book`: stores title, author, ID, and availability; implements the
  `Borrowable` functions.
- `User`: abstract base class storing a name and ID.
- `Student`, `Teacher`, and `Engineer`: override `display_info()`.
- `Library`: stores `vector<Book*>` and `vector<User*>`; adds and displays
  records and handles borrowing, return, and availability checks by book ID.

## Ownership choice

The raw pointers in the vectors are non-owning references required by the UML.
All sample books and users are created normally in `main`, so the program does
not call `new` or `delete`.

## Program flow

1. Create generic sample books and users.
2. Add their addresses to the library.
3. Display the menu.
4. Search for a book by ID before borrowing, returning, or checking it.
5. Update and display the book's availability.

## Compile

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o library
```
