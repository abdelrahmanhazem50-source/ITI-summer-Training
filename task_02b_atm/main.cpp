#include <iostream>

int main()
{
    double balance = 1000.0;
    int choice;

    do
    {
        std::cout << "\n===== ATM Menu =====\n";
        std::cout << "1. Check balance\n";
        std::cout << "2. Deposit\n";
        std::cout << "3. Withdraw\n";
        std::cout << "4. Exit\n";
        std::cout << "Choose: ";
        std::cin >> choice;

        switch (choice)
        {
        case 1:
            std::cout << "Current balance: " << balance
                      << " money units\n";
            break;
        case 2:
        {
            double amount;
            std::cout << "Enter deposit amount: ";
            std::cin >> amount;

            if (amount <= 0)
            {
                std::cout << "The amount must be greater than zero.\n";
            }
            else
            {
                balance += amount;
                std::cout << "Deposit completed. New balance: "
                          << balance << " money units\n";
            }
            break;
        }
        case 3:
        {
            double amount;
            std::cout << "Enter withdrawal amount: ";
            std::cin >> amount;

            if (amount <= 0)
            {
                std::cout << "The amount must be greater than zero.\n";
            }
            else if (amount > balance)
            {
                std::cout << "Insufficient balance.\n";
            }
            else
            {
                balance -= amount;
                std::cout << "Withdrawal completed. New balance: "
                          << balance << " money units\n";
            }
            break;
        }
        case 4:
            std::cout << "Program closed.\n";
            break;
        default:
            std::cout << "Invalid menu choice.\n";
        }
    } while (choice != 4);

    return 0;
}
