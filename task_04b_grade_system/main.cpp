#include <iostream>
#include <string>

int readMark(const std::string &subject)
{
    int mark;

    do
    {
        std::cout << "Enter " << subject << " mark (0-100): ";
        std::cin >> mark;

        if (mark < 0 || mark > 100)
        {
            std::cout << "Invalid mark.\n";
        }
    } while (mark < 0 || mark > 100);

    return mark;
}

void inputMarks(int *math, int *physics, int *english)
{
    *math = readMark("Math");
    *physics = readMark("Physics");
    *english = readMark("English");
}

double calculateAverage(int *math, int *physics, int *english)
{
    return (*math + *physics + *english) / 3.0;
}

char calculateGrade(double average)
{
    if (average >= 90)
    {
        return 'A';
    }
    if (average >= 80)
    {
        return 'B';
    }
    if (average >= 70)
    {
        return 'C';
    }
    if (average >= 60)
    {
        return 'D';
    }

    return 'F';
}

void printReport(std::string name, int *math, int *physics, int *english)
{
    double average = calculateAverage(math, physics, english);

    std::cout << "\n===== Student Report =====\n";
    std::cout << "Student: " << name << '\n';
    std::cout << "Math: " << *math << '\n';
    std::cout << "Physics: " << *physics << '\n';
    std::cout << "English: " << *english << '\n';
    std::cout << "Average: " << average << "%\n";
    std::cout << "Grade: " << calculateGrade(average) << '\n';
}

int main()
{
    std::string studentName;
    int math;
    int physics;
    int english;
    int choice;

    std::cout << "Enter student name: ";
    std::getline(std::cin, studentName);

    inputMarks(&math, &physics, &english);
    printReport(studentName, &math, &physics, &english);

    do
    {
        std::cout << "\n===== Grade Menu =====\n";
        std::cout << "1. Update a mark\n";
        std::cout << "2. Recalculate average\n";
        std::cout << "3. Print report again\n";
        std::cout << "4. Exit\n";
        std::cout << "Choose: ";
        std::cin >> choice;

        switch (choice)
        {
        case 1:
        {
            int subjectChoice;
            std::cout << "1. Math\n";
            std::cout << "2. Physics\n";
            std::cout << "3. English\n";
            std::cout << "Choose the subject: ";
            std::cin >> subjectChoice;

            if (subjectChoice == 1)
            {
                math = readMark("Math");
            }
            else if (subjectChoice == 2)
            {
                physics = readMark("Physics");
            }
            else if (subjectChoice == 3)
            {
                english = readMark("English");
            }
            else
            {
                std::cout << "Invalid subject choice.\n";
            }
            break;
        }
        case 2:
            std::cout << "Current average: "
                      << calculateAverage(&math, &physics, &english)
                      << "%\n";
            break;
        case 3:
            printReport(studentName, &math, &physics, &english);
            break;
        case 4:
            std::cout << "Program closed.\n";
            break;
        default:
            std::cout << "Invalid menu choice.\n";
        }
    } while (choice != 4);

    return 0;
}
