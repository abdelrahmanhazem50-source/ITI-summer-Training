#include <cctype>
#include <iostream>
#include <string>

std::string reverseText(const std::string &text)
{
    std::string result;

    for (int index = static_cast<int>(text.length()) - 1;
         index >= 0; index--)
    {
        result += text[index];
    }

    return result;
}

int countCharacter(const std::string &text, char wantedCharacter)
{
    int count = 0;

    for (char character : text)
    {
        if (character == wantedCharacter)
        {
            count++;
        }
    }

    return count;
}

std::string findLongestWord(const std::string &text)
{
    std::string currentWord;
    std::string longestWord;

    for (int index = 0; index <= static_cast<int>(text.length()); index++)
    {
        if (index < static_cast<int>(text.length()) && text[index] != ' ')
        {
            currentWord += text[index];
        }
        else
        {
            if (currentWord.length() > longestWord.length())
            {
                longestWord = currentWord;
            }
            currentWord.clear();
        }
    }

    return longestWord;
}

std::string removeSpaces(const std::string &text)
{
    std::string result;

    for (char character : text)
    {
        if (character != ' ')
        {
            result += character;
        }
    }

    return result;
}

std::string changeCase(const std::string &text, bool makeUppercase)
{
    std::string result = text;

    for (int index = 0; index < static_cast<int>(result.length()); index++)
    {
        if (makeUppercase)
        {
            result[index] =
                static_cast<char>(std::toupper(result[index]));
        }
        else
        {
            result[index] =
                static_cast<char>(std::tolower(result[index]));
        }
    }

    return result;
}

int main()
{
    std::string text;
    int choice;

    std::cout << "Enter a line of text: ";
    std::getline(std::cin, text);

    std::cout << "Length: " << text.length() << '\n';
    std::cout << "Size: " << text.size() << '\n';
    std::cout << "Capacity: " << text.capacity() << '\n';
    std::cout << "Is empty? " << (text.empty() ? "Yes" : "No") << '\n';

    if (!text.empty())
    {
        std::cout << "First character: " << text.front() << '\n';
        std::cout << "Last character: " << text.back() << '\n';
    }

    do
    {
        std::cout << "\n===== String Menu =====\n";
        std::cout << "1. Reverse text\n";
        std::cout << "2. Count a character\n";
        std::cout << "3. Find the longest word\n";
        std::cout << "4. Remove spaces\n";
        std::cout << "5. Search and replace the first match\n";
        std::cout << "6. Convert to upper and lower case\n";
        std::cout << "7. Demonstrate insert, erase, append, and swap\n";
        std::cout << "8. Exit\n";
        std::cout << "Choose: ";
        std::cin >> choice;
        std::cin.ignore(1000, '\n');

        switch (choice)
        {
        case 1:
            std::cout << "Reversed: " << reverseText(text) << '\n';
            break;
        case 2:
        {
            char wantedCharacter;
            std::cout << "Enter one character: ";
            std::cin >> wantedCharacter;
            std::cin.ignore(1000, '\n');
            std::cout << "Count: "
                      << countCharacter(text, wantedCharacter) << '\n';
            break;
        }
        case 3:
            std::cout << "Longest word: " << findLongestWord(text) << '\n';
            break;
        case 4:
            std::cout << "Without spaces: " << removeSpaces(text) << '\n';
            break;
        case 5:
        {
            std::string searchText;
            std::string replacementText;

            std::cout << "Text to find: ";
            std::getline(std::cin, searchText);
            std::cout << "Replacement text: ";
            std::getline(std::cin, replacementText);

            std::string changedText = text;
            std::size_t position = changedText.find(searchText);

            if (position == std::string::npos)
            {
                std::cout << "The search text was not found.\n";
            }
            else
            {
                changedText.replace(position, searchText.length(),
                                    replacementText);
                std::cout << "Result: " << changedText << '\n';
            }
            break;
        }
        case 6:
            std::cout << "Uppercase: " << changeCase(text, true) << '\n';
            std::cout << "Lowercase: " << changeCase(text, false) << '\n';
            break;
        case 7:
        {
            std::string first = text;
            std::string second = "Sample";

            first.push_back('!');
            std::cout << "After push_back(): " << first << '\n';
            first.pop_back();
            std::cout << "After pop_back(): " << first << '\n';

            first.insert(0, "[");
            first.append("]");
            std::cout << "After insert and append: " << first << '\n';

            first.erase(0, 1);
            if (!first.empty())
            {
                first.erase(first.length() - 1, 1);
            }
            std::cout << "After erase: " << first << '\n';

            if (first.length() > 2)
            {
                std::cout << "Character using at(2): " << first.at(2) << '\n';
                std::cout << "Character using [2]: " << first[2] << '\n';
            }

            int partLength = 5;
            if (first.length() < 5)
            {
                partLength = static_cast<int>(first.length());
            }
            std::cout << "Substring: " << first.substr(0, partLength) << '\n';
            std::cout << "C-style view using c_str(): " << first.c_str()
                      << '\n';

            first.reserve(50);
            std::cout << "Capacity after reserve(50): "
                      << first.capacity() << '\n';
            first.shrink_to_fit();
            std::cout << "Capacity after shrink_to_fit(): "
                      << first.capacity() << '\n';

            first.swap(second);
            std::cout << "First string after swap: " << first << '\n';
            std::cout << "Second string after swap: " << second << '\n';
            std::cout << "Comparison result: " << first.compare(second)
                      << '\n';
            break;
        }
        case 8:
            std::cout << "Program closed.\n";
            break;
        default:
            std::cout << "Invalid menu choice.\n";
        }
    } while (choice != 8);

    return 0;
}
