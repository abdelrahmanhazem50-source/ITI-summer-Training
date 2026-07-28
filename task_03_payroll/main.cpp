#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

double readNonNegativeNumber(const std::string &message)
{
    double value;

    do
    {
        std::cout << message;
        std::cin >> value;

        if (value < 0)
        {
            std::cout << "Please enter zero or a positive number.\n";
        }
    } while (value < 0);

    return value;
}

double calculateBasePay(double hoursWorked, double hourlyRate)
{
    return hoursWorked * hourlyRate;
}

double calculateBonus(double baseSalary, char position)
{
    if (position == 'm')
    {
        return baseSalary * 0.15;
    }

    return baseSalary * 0.10;
}

double calculateTax(double grossSalary)
{
    return grossSalary * 0.15;
}

int main()
{
    std::string employeeName;
    int employeeID;
    char position;

    std::cout << "===== Payroll Calculator =====\n";
    std::cout << "Enter employee name: ";
    std::getline(std::cin, employeeName);

    do
    {
        std::cout << "Enter a positive employee ID: ";
        std::cin >> employeeID;
    } while (employeeID <= 0);

    double hoursWorked =
        readNonNegativeNumber("Enter working hours: ");
    double hourlyRate =
        readNonNegativeNumber("Enter hourly rate: ");

    do
    {
        std::cout << "Enter position (e = employee, m = manager): ";
        std::cin >> position;
        position = static_cast<char>(std::tolower(position));
    } while (position != 'e' && position != 'm');

    double baseSalary = calculateBasePay(hoursWorked, hourlyRate);
    double bonus = calculateBonus(baseSalary, position);
    double grossSalary = baseSalary + bonus;
    double tax = calculateTax(grossSalary);
    double netSalary = grossSalary - tax;

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n===== Payroll Report =====\n";
    std::cout << "Employee: " << employeeName << '\n';
    std::cout << "ID: " << employeeID << '\n';
    std::cout << "Position: "
              << (position == 'm' ? "Manager" : "Employee") << '\n';
    std::cout << "Working hours: " << hoursWorked << '\n';
    std::cout << "Hourly rate: " << hourlyRate << " units\n";
    std::cout << "Base salary: " << baseSalary << " units\n";
    std::cout << "Bonus: " << bonus << " units\n";
    std::cout << "Gross salary: " << grossSalary << " units\n";
    std::cout << "Tax: " << tax << " units\n";
    std::cout << "Net salary: " << netSalary << " units\n";

    return 0;
}
