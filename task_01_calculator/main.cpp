#include <iostream>

int main()
{
    char operation;

    std::cout << "Choose an operator (+, -, *, /, %): ";
    std::cin >> operation;

    while (operation != '+' && operation != '-' && operation != '*' &&
           operation != '/' && operation != '%')
    {
        std::cout << "Invalid operator. Choose again: ";
        std::cin >> operation;
    }

    if (operation == '%')
    {
        int firstNumber;
        int secondNumber;

        std::cout << "Enter the first whole number: ";
        std::cin >> firstNumber;
        std::cout << "Enter the second whole number: ";
        std::cin >> secondNumber;

        if (secondNumber == 0)
        {
            std::cout << "Error: modulo by zero is not allowed.\n";
        }
        else
        {
            std::cout << "Result: " << firstNumber % secondNumber << '\n';
        }
    }
    else
    {
        double firstNumber;
        double secondNumber;

        std::cout << "Enter the first number: ";
        std::cin >> firstNumber;
        std::cout << "Enter the second number: ";
        std::cin >> secondNumber;

        switch (operation)
        {
        case '+':
            std::cout << "Result: " << firstNumber + secondNumber << '\n';
            break;
        case '-':
            std::cout << "Result: " << firstNumber - secondNumber << '\n';
            break;
        case '*':
            std::cout << "Result: " << firstNumber * secondNumber << '\n';
            break;
        case '/':
            if (secondNumber == 0)
            {
                std::cout << "Error: division by zero is not allowed.\n";
            }
            else
            {
                std::cout << "Result: " << firstNumber / secondNumber << '\n';
            }
            break;
        }
    }

    return 0;
}
