#include <iostream>
#include <string>
#include <vector>

class Student
{
private:
    std::string name;
    int id;
    int age;
    double average;

    char calculateLetterGrade() const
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

public:
    Student(const std::string &studentName, int studentID,
            int studentAge, double studentAverage)
    {
        name = studentName;
        id = studentID;
        age = studentAge;
        average = studentAverage;
    }

    std::string getName() const
    {
        return name;
    }

    int getID() const
    {
        return id;
    }

    int getAge() const
    {
        return age;
    }

    double getAverage() const
    {
        return average;
    }

    void setAverage(double newAverage)
    {
        average = newAverage;
    }

    void display() const
    {
        std::cout << "Name: " << name
                  << " | ID: " << id
                  << " | Age: " << age
                  << " | Average: " << average
                  << " | Grade: " << calculateLetterGrade() << '\n';
    }
};

class StudentManagementSystem
{
private:
    std::vector<Student> students;

public:
    bool idExists(int id) const
    {
        for (const Student &student : students)
        {
            if (student.getID() == id)
            {
                return true;
            }
        }

        return false;
    }

    void addStudent(const Student &student)
    {
        students.push_back(student);
        std::cout << "Student record added.\n";
    }

    void showAllStudents() const
    {
        if (students.empty())
        {
            std::cout << "No student records are available.\n";
            return;
        }

        std::cout << "\n===== Student Records =====\n";
        for (const Student &student : students)
        {
            student.display();
        }
    }

    void searchStudent(int id) const
    {
        for (const Student &student : students)
        {
            if (student.getID() == id)
            {
                std::cout << "Record found:\n";
                student.display();
                return;
            }
        }

        std::cout << "Student record not found.\n";
    }

    void updateAverage(int id, double newAverage)
    {
        for (Student &student : students)
        {
            if (student.getID() == id)
            {
                student.setAverage(newAverage);
                std::cout << "Average updated.\n";
                return;
            }
        }

        std::cout << "Student record not found.\n";
    }

    void deleteStudent(int id)
    {
        for (int index = 0; index < static_cast<int>(students.size());
             index++)
        {
            if (students[index].getID() == id)
            {
                students.erase(students.begin() + index);
                std::cout << "Student record deleted.\n";
                return;
            }
        }

        std::cout << "Student record not found.\n";
    }
};

double readAverage()
{
    double average;

    do
    {
        std::cout << "Enter average (0-100): ";
        std::cin >> average;
    } while (average < 0 || average > 100);

    return average;
}

int main()
{
    StudentManagementSystem system;
    int choice;

    do
    {
        std::cout << "\n===== Student Management =====\n";
        std::cout << "1. Add student\n";
        std::cout << "2. Show all students\n";
        std::cout << "3. Search by ID\n";
        std::cout << "4. Update average\n";
        std::cout << "5. Delete student\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose: ";
        std::cin >> choice;

        if (choice == 1)
        {
            std::string name;
            int id;
            int age;

            std::cout << "Enter student ID: ";
            std::cin >> id;

            if (system.idExists(id))
            {
                std::cout << "That ID is already in use.\n";
                continue;
            }

            std::cin.ignore(1000, '\n');
            std::cout << "Enter student name: ";
            std::getline(std::cin, name);

            do
            {
                std::cout << "Enter student age: ";
                std::cin >> age;
            } while (age <= 0);

            double average = readAverage();
            system.addStudent(Student(name, id, age, average));
        }
        else if (choice == 2)
        {
            system.showAllStudents();
        }
        else if (choice == 3)
        {
            int id;
            std::cout << "Enter ID: ";
            std::cin >> id;
            system.searchStudent(id);
        }
        else if (choice == 4)
        {
            int id;
            std::cout << "Enter ID: ";
            std::cin >> id;
            double average = readAverage();
            system.updateAverage(id, average);
        }
        else if (choice == 5)
        {
            int id;
            std::cout << "Enter ID: ";
            std::cin >> id;
            system.deleteStudent(id);
        }
        else if (choice != 0)
        {
            std::cout << "Invalid menu choice.\n";
        }
    } while (choice != 0);

    std::cout << "Program closed.\n";
    return 0;
}
