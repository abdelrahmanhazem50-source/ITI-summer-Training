#include <iostream>
#include <vector>

void printVector(const std::vector<int> &numbers)
{
    for (int number : numbers)
    {
        std::cout << number << ' ';
    }
    std::cout << '\n';
}

bool isSortedAscending(const std::vector<int> &numbers)
{
    for (int index = 0; index < static_cast<int>(numbers.size()) - 1;
         index++)
    {
        if (numbers[index] > numbers[index + 1])
        {
            return false;
        }
    }

    return true;
}

void reverseInPlace(std::vector<int> &numbers)
{
    int left = 0;
    int right = static_cast<int>(numbers.size()) - 1;

    while (left < right)
    {
        int temporary = numbers[left];
        numbers[left] = numbers[right];
        numbers[right] = temporary;

        left++;
        right--;
    }
}

void printFrequencies(const std::vector<int> &numbers)
{
    for (int index = 0; index < static_cast<int>(numbers.size()); index++)
    {
        bool alreadyPrinted = false;

        for (int previous = 0; previous < index; previous++)
        {
            if (numbers[index] == numbers[previous])
            {
                alreadyPrinted = true;
                break;
            }
        }

        if (!alreadyPrinted)
        {
            int count = 0;

            for (int number : numbers)
            {
                if (number == numbers[index])
                {
                    count++;
                }
            }

            std::cout << numbers[index] << " appears "
                      << count << " time(s)\n";
        }
    }
}

void bubbleSort(std::vector<int> &numbers)
{
    for (int pass = 0; pass < static_cast<int>(numbers.size()) - 1; pass++)
    {
        for (int index = 0;
             index < static_cast<int>(numbers.size()) - 1 - pass;
             index++)
        {
            if (numbers[index] > numbers[index + 1])
            {
                int temporary = numbers[index];
                numbers[index] = numbers[index + 1];
                numbers[index + 1] = temporary;
            }
        }
    }
}

bool findSecondLargest(const std::vector<int> &numbers, int &secondLargest)
{
    if (numbers.size() < 2)
    {
        return false;
    }

    int largest = numbers[0];

    for (int number : numbers)
    {
        if (number > largest)
        {
            largest = number;
        }
    }

    bool secondFound = false;

    for (int number : numbers)
    {
        if (number < largest &&
            (!secondFound || number > secondLargest))
        {
            secondLargest = number;
            secondFound = true;
        }
    }

    return secondFound;
}

std::vector<int> removeDuplicates(const std::vector<int> &numbers)
{
    std::vector<int> result;

    for (int number : numbers)
    {
        bool found = false;

        for (int savedNumber : result)
        {
            if (number == savedNumber)
            {
                found = true;
                break;
            }
        }

        if (!found)
        {
            result.push_back(number);
        }
    }

    return result;
}

int main()
{
    int size;

    do
    {
        std::cout << "Enter the number of values: ";
        std::cin >> size;
    } while (size <= 0);

    std::vector<int> numbers(size);

    std::cout << "Enter the values: ";
    for (int index = 0; index < size; index++)
    {
        std::cin >> numbers[index];
    }

    std::cout << "\nOriginal vector: ";
    printVector(numbers);
    std::cout << "Sorted already? "
              << (isSortedAscending(numbers) ? "Yes" : "No") << '\n';

    std::vector<int> reversedNumbers = numbers;
    reverseInPlace(reversedNumbers);
    std::cout << "Reversed vector: ";
    printVector(reversedNumbers);

    std::cout << "\nFrequencies:\n";
    printFrequencies(numbers);

    int secondLargest = 0;
    if (findSecondLargest(numbers, secondLargest))
    {
        std::cout << "\nSecond-largest distinct value: "
                  << secondLargest << '\n';
    }
    else
    {
        std::cout << "\nThere is no second-largest distinct value.\n";
    }

    std::vector<int> sortedNumbers = numbers;
    bubbleSort(sortedNumbers);
    std::cout << "Sorted vector: ";
    printVector(sortedNumbers);

    std::vector<int> uniqueNumbers = removeDuplicates(numbers);
    std::cout << "Without duplicates: ";
    printVector(uniqueNumbers);

    return 0;
}
