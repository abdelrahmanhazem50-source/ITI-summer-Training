#include <iostream>
#include <string>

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

int main()
{
    const int SUBJECT_COUNT = 5;
    std::string studentName;
    int marks[SUBJECT_COUNT];
    int total = 0;

    std::cout << "===== Five-Subject Grade System =====\n";
    std::cout << "Enter student name: ";
    std::getline(std::cin, studentName);

    for (int index = 0; index < SUBJECT_COUNT; index++)
    {
        do
        {
            std::cout << "Enter mark for Subject " << index + 1
                      << " (0-100): ";
            std::cin >> marks[index];

            if (marks[index] < 0 || marks[index] > 100)
            {
                std::cout << "The mark must be from 0 to 100.\n";
            }
        } while (marks[index] < 0 || marks[index] > 100);

        total += marks[index];
    }

    double average = total / static_cast<double>(SUBJECT_COUNT);

    std::cout << "\n===== Grade Report =====\n";
    std::cout << "Student: " << studentName << '\n';

    for (int index = 0; index < SUBJECT_COUNT; index++)
    {
        std::cout << "Subject " << index + 1 << ": "
                  << marks[index] << '\n';
    }

    std::cout << "Total: " << total << " / 500\n";
    std::cout << "Average: " << average << "%\n";
    std::cout << "Grade: " << calculateGrade(average) << '\n';

    return 0;
}
