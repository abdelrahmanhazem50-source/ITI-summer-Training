#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Borrowable
{
public:
    virtual void borrow_book() = 0;
    virtual void return_book() = 0;
    virtual bool check_availability() const = 0;

    virtual ~Borrowable()
    {
    }
};

class Book : public Borrowable
{
private:
    std::string title;
    std::string author;
    int id;
    bool available;

public:
    Book(const std::string &book_title,
         const std::string &book_author,
         int book_id)
    {
        title = book_title;
        author = book_author;
        id = book_id;
        available = true;
    }

    int get_id() const
    {
        return id;
    }

    void display_info() const
    {
        std::cout << "ID: " << id
                  << " | Title: " << title
                  << " | Author: " << author
                  << " | Status: "
                  << (available ? "Available" : "Borrowed")
                  << '\n';
    }

    void borrow_book() override
    {
        if (available)
        {
            available = false;
            std::cout << "Book borrowed successfully.\n";
        }
        else
        {
            std::cout << "The book is not available.\n";
        }
    }

    void return_book() override
    {
        if (!available)
        {
            available = true;
            std::cout << "Book returned successfully.\n";
        }
        else
        {
            std::cout << "The book is already available.\n";
        }
    }

    bool check_availability() const override
    {
        return available;
    }
};

class User
{
protected:
    std::string name;
    int id;

public:
    User(const std::string &user_name, int user_id)
    {
        name = user_name;
        id = user_id;
    }

    virtual void display_info() const = 0;

    virtual ~User()
    {
    }
};

class Student : public User
{
public:
    Student(const std::string &user_name, int user_id)
        : User(user_name, user_id)
    {
    }

    void display_info() const override
    {
        std::cout << "Student | Name: " << name
                  << " | ID: " << id << '\n';
    }
};

class Teacher : public User
{
public:
    Teacher(const std::string &user_name, int user_id)
        : User(user_name, user_id)
    {
    }

    void display_info() const override
    {
        std::cout << "Teacher | Name: " << name
                  << " | ID: " << id << '\n';
    }
};

class Engineer : public User
{
public:
    Engineer(const std::string &user_name, int user_id)
        : User(user_name, user_id)
    {
    }

    void display_info() const override
    {
        std::cout << "Engineer | Name: " << name
                  << " | ID: " << id << '\n';
    }
};

class Library
{
private:
    std::vector<std::unique_ptr<Book>> books;
    std::vector<std::unique_ptr<User>> users;

    Book *find_book(int id) const
    {
        for (const std::unique_ptr<Book> &book : books)
        {
            if (book->get_id() == id)
            {
                return book.get();
            }
        }

        return nullptr;
    }

public:
    void add_book(std::unique_ptr<Book> book)
    {
        books.push_back(std::move(book));
    }

    void add_user(std::unique_ptr<User> user)
    {
        users.push_back(std::move(user));
    }

    void display_books() const
    {
        std::cout << "\n===== Books =====\n";
        for (const std::unique_ptr<Book> &book : books)
        {
            book->display_info();
        }
    }

    void display_users() const
    {
        std::cout << "\n===== Users =====\n";
        for (const std::unique_ptr<User> &user : users)
        {
            user->display_info();
        }
    }

    void borrow_book_by_id(int id)
    {
        Book *book = find_book(id);

        if (book == nullptr)
        {
            std::cout << "Book not found.\n";
            return;
        }

        book->borrow_book();
    }

    void return_book_by_id(int id)
    {
        Book *book = find_book(id);

        if (book == nullptr)
        {
            std::cout << "Book not found.\n";
            return;
        }

        book->return_book();
    }

    void check_book_availability_by_id(int id) const
    {
        Book *book = find_book(id);

        if (book == nullptr)
        {
            std::cout << "Book not found.\n";
            return;
        }

        std::cout << (book->check_availability()
                          ? "The book is available.\n"
                          : "The book is currently borrowed.\n");
    }
};

int main()
{
    Library library;

    library.add_book(
        std::make_unique<Book>("Sample Book A", "Author A", 201));
    library.add_book(
        std::make_unique<Book>("Sample Book B", "Author B", 202));
    library.add_book(
        std::make_unique<Book>("Sample Book C", "Author C", 203));

    library.add_user(std::make_unique<Student>("User A", 11));
    library.add_user(std::make_unique<Teacher>("User B", 12));
    library.add_user(std::make_unique<Engineer>("User C", 13));

    int choice;

    do
    {
        std::cout << "\n===== Smart-Pointer Library Menu =====\n";
        std::cout << "1. Display books\n";
        std::cout << "2. Display users\n";
        std::cout << "3. Borrow a book\n";
        std::cout << "4. Return a book\n";
        std::cout << "5. Check availability\n";
        std::cout << "6. Exit\n";
        std::cout << "Choose: ";
        std::cin >> choice;

        if (choice >= 3 && choice <= 5)
        {
            int book_id;
            std::cout << "Enter book ID: ";
            std::cin >> book_id;

            if (choice == 3)
            {
                library.borrow_book_by_id(book_id);
            }
            else if (choice == 4)
            {
                library.return_book_by_id(book_id);
            }
            else
            {
                library.check_book_availability_by_id(book_id);
            }
        }
        else if (choice == 1)
        {
            library.display_books();
        }
        else if (choice == 2)
        {
            library.display_users();
        }
        else if (choice != 6)
        {
            std::cout << "Invalid menu choice.\n";
        }
    } while (choice != 6);

    std::cout << "Program closed.\n";
    return 0;
}
