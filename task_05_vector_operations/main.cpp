#include <iostream>
#include <vector>

void printVector(const std::vector<int> &numbers)
{
    if (numbers.empty())
    {
        std::cout << "(empty)";
    }
    else
    {
        for (int number : numbers)
        {
            std::cout << number << ' ';
        }
    }

    std::cout << '\n';
}

int main()
{
    std::vector<int> numbers = {1, 2, 3, 4, 5};

    std::cout << "Original vector: ";
    printVector(numbers);

    std::cout << "Size: " << numbers.size() << '\n';
    std::cout << "Capacity: " << numbers.capacity() << '\n';
    std::cout << "Maximum possible size: " << numbers.max_size() << '\n';
    std::cout << "Is empty? " << (numbers.empty() ? "Yes" : "No") << '\n';
    std::cout << "First element: " << numbers.front() << '\n';
    std::cout << "Last element: " << numbers.back() << '\n';
    std::cout << "Element at index 2 using at(): " << numbers.at(2) << '\n';
    std::cout << "Element at index 3 using []: " << numbers[3] << '\n';

    numbers.push_back(6);
    std::cout << "\nAfter push_back(6): ";
    printVector(numbers);

    numbers.emplace_back(7);
    std::cout << "After emplace_back(7): ";
    printVector(numbers);

    numbers.pop_back();
    numbers.pop_back();
    std::cout << "After two pop_back() calls: ";
    printVector(numbers);

    numbers.insert(numbers.begin() + 2, 10);
    std::cout << "After inserting 10 at index 2: ";
    printVector(numbers);

    numbers.erase(numbers.begin() + 2);
    std::cout << "After erasing index 2: ";
    printVector(numbers);

    numbers.resize(7);
    std::cout << "After resize(7): ";
    printVector(numbers);

    numbers.assign(3, 100);
    std::cout << "After assign(3, 100): ";
    printVector(numbers);

    std::vector<int> otherNumbers = {20, 30};
    numbers.swap(otherNumbers);

    std::cout << "First vector after swap: ";
    printVector(numbers);
    std::cout << "Second vector after swap: ";
    printVector(otherNumbers);

    numbers.reserve(10);
    std::cout << "Capacity after reserve(10): " << numbers.capacity() << '\n';
    numbers.shrink_to_fit();
    std::cout << "Capacity after shrink_to_fit(): "
              << numbers.capacity() << '\n';

    if (!numbers.empty())
    {
        std::cout << "First value using data(): " << *numbers.data() << '\n';
    }

    std::cout << "Using begin() and end(): ";
    for (std::vector<int>::iterator position = numbers.begin();
         position != numbers.end(); position++)
    {
        std::cout << *position << ' ';
    }
    std::cout << '\n';

    std::cout << "Using rbegin() and rend(): ";
    for (std::vector<int>::reverse_iterator position = numbers.rbegin();
         position != numbers.rend(); position++)
    {
        std::cout << *position << ' ';
    }
    std::cout << '\n';

    std::vector<int> comparisonVector = numbers;
    std::cout << "Equal to an identical copy? "
              << (numbers == comparisonVector ? "Yes" : "No") << '\n';

    numbers.clear();
    std::cout << "After clear(): ";
    printVector(numbers);

    return 0;
}
