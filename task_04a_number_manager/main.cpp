#include <iostream>

void increment(int *num)
{
    (*num)++;
}

void decrement(int *num)
{
    (*num)--;
}

void reset(int *num)
{
    *num = 0;
}

void printNumber(int *num)
{
    std::cout << "Current Number = " << *num << '\n';
}

int main()
{
    int number;
    int choice;

    std::cout << "Enter a whole number: ";
    std::cin >> number;

    do
    {
        std::cout << "\n===== Number Manager =====\n";
        std::cout << "1. Increment\n";
        std::cout << "2. Decrement\n";
        std::cout << "3. Reset to zero\n";
        std::cout << "4. Show number\n";
        std::cout << "5. Exit\n";
        std::cout << "Choose: ";
        std::cin >> choice;

        switch (choice)
        {
        case 1:
            increment(&number);
            printNumber(&number);
            break;
        case 2:
            decrement(&number);
            printNumber(&number);
            break;
        case 3:
            reset(&number);
            printNumber(&number);
            break;
        case 4:
            printNumber(&number);
            break;
        case 5:
            std::cout << "Program closed.\n";
            break;
        default:
            std::cout << "Invalid menu choice.\n";
        }
    } while (choice != 5);

    return 0;
}
