#include "Bank.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

int readInteger(const std::string& message)
{
    int value;

    while (true)
    {
        std::cout << message;
        if (std::cin >> value)
        {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }

        std::cout << "Please enter a valid whole number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double readDouble(const std::string& message)
{
    double value;

    while (true)
    {
        std::cout << message;
        if (std::cin >> value)
        {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }

        std::cout << "Please enter a valid number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string readText(const std::string& message)
{
    std::string text;
    std::cout << message;
    std::getline(std::cin, text);
    return text;
}

void showMenu()
{
    std::cout << "\n========== Bank System ==========\n"
              << "1) Create account\n"
              << "2) Deposit\n"
              << "3) Withdraw\n"
              << "4) Transfer\n"
              << "5) Display all accounts\n"
              << "6) Search account by owner\n"
              << "7) Exit\n"
              << "=================================\n";
}

void createAccountMenu(Bank& bank)
{
    int type = readInteger("Choose account type (1 Savings, 2 Checking): ");
    std::string id = readText("Account ID: ");
    std::string owner = readText("Owner name: ");
    double balance = readDouble("Starting balance: ");

    if (type == 1)
    {
        double minimumBalance = readDouble("Minimum balance: ");
        bank.createSavingsAccount(id, owner, balance, minimumBalance);
    }
    else if (type == 2)
    {
        double overdraftLimit = readDouble("Overdraft limit: ");
        bank.createCheckingAccount(id, owner, balance, overdraftLimit);
    }
    else
    {
        throw std::invalid_argument("Unknown account type.");
    }

    std::cout << "Account created successfully.\n";
}

int main()
{
    Bank bank("data/accounts.txt", "data/transactions.txt");

    try
    {
        bank.loadAccounts();
    }
    catch (const std::exception& error)
    {
        std::cout << "Could not load saved accounts: " << error.what() << '\n';
    }

    std::cout << "Saved accounts loaded.\n";

    while (true)
    {
        showMenu();
        int choice = readInteger("Enter your choice: ");

        try
        {
            if (choice == 1)
            {
                createAccountMenu(bank);
            }
            else if (choice == 2)
            {
                std::string id = readText("Account ID: ");
                double amount = readDouble("Deposit amount: ");
                bank.deposit(id, amount);
                std::cout << "Deposit completed.\n";
            }
            else if (choice == 3)
            {
                std::string id = readText("Account ID: ");
                double amount = readDouble("Withdrawal amount: ");
                bank.withdraw(id, amount);
                std::cout << "Withdrawal completed.\n";
            }
            else if (choice == 4)
            {
                std::string fromId = readText("Source account ID: ");
                std::string toId = readText("Destination account ID: ");
                double amount = readDouble("Transfer amount: ");
                bank.transfer(fromId, toId, amount);
                std::cout << "Transfer completed.\n";
            }
            else if (choice == 5)
            {
                bank.displayAllAccounts();
            }
            else if (choice == 6)
            {
                std::string owner = readText("Enter all or part of the owner name: ");
                bank.searchByOwner(owner);
            }
            else if (choice == 7)
            {
                bank.saveAccounts();
                std::cout << "Data saved. Goodbye.\n";
                break;
            }
            else
            {
                std::cout << "Choose a number from 1 to 7.\n";
            }
        }
        catch (const std::exception& error)
        {
            std::cout << "Operation failed: " << error.what() << '\n';
        }
    }

    return 0;
}
