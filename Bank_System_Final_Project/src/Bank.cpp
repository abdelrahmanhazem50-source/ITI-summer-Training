#include "Bank.h"
#include "CheckingAccount.h"
#include "SavingsAccount.h"

#include <algorithm>
#include <chrono>
#include <cctype>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

Bank::Bank(const std::string& accountsFile,
           const std::string& transactionsFile)
    : accountsFile(accountsFile), transactionsFile(transactionsFile)
{
}

std::shared_ptr<Account> Bank::findAccount(const std::string& id) const
{
    auto accountIt = std::find_if(accounts.begin(), accounts.end(),
        [&id](const std::shared_ptr<Account>& account)
        {
            return account->getId() == id;
        });

    if (accountIt == accounts.end())
        throw std::runtime_error("Account was not found.");

    return *accountIt;
}

void Bank::loadAccounts()
{
    accounts.clear();

    std::ifstream file(accountsFile);
    if (!file)
    {
        // First run is allowed to start with no accounts file.
        return;
    }

    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line))
    {
        lineNumber++;
        if (line.empty())
            continue;

        try
        {
            std::stringstream stream(line);
            std::string type;
            std::string id;
            std::string owner;
            std::string balanceText;
            std::string ruleText;

            std::getline(stream, type, '|');
            std::getline(stream, id, '|');
            std::getline(stream, owner, '|');
            std::getline(stream, balanceText, '|');
            std::getline(stream, ruleText);

            double balance = std::stod(balanceText);
            double ruleValue = std::stod(ruleText);

            if (type == "Savings")
            {
                accounts.push_back(std::make_shared<SavingsAccount>(
                    id, owner, balance, ruleValue));
            }
            else if (type == "Checking")
            {
                accounts.push_back(std::make_shared<CheckingAccount>(
                    id, owner, balance, ruleValue));
            }
            else
            {
                throw std::runtime_error("Unknown account type.");
            }
        }
        catch (const std::exception& error)
        {
            std::cerr << "Skipped invalid line " << lineNumber
                      << ": " << error.what() << '\n';
        }
    }
}

void Bank::saveAccounts() const
{
    std::ofstream file(accountsFile);
    if (!file)
        throw std::runtime_error("Could not save the accounts file.");

    file << std::fixed << std::setprecision(2);

    for (const auto& account : accounts)
    {
        file << account->getType() << '|'
             << account->getId() << '|'
             << account->getOwnerName() << '|'
             << account->getBalance() << '|'
             << account->getAccountRuleValue() << '\n';
    }
}

void Bank::createSavingsAccount(const std::string& id,
                                const std::string& owner,
                                double startingBalance,
                                double minimumBalance)
{
    auto duplicate = std::find_if(accounts.begin(), accounts.end(),
        [&id](const std::shared_ptr<Account>& account)
        {
            return account->getId() == id;
        });

    if (duplicate != accounts.end())
        throw std::runtime_error("This account ID already exists.");

    accounts.push_back(std::make_shared<SavingsAccount>(
        id, owner, startingBalance, minimumBalance));

    saveAccounts();
    logTransaction(id, "CREATE", startingBalance, "Savings account created");
}

void Bank::createCheckingAccount(const std::string& id,
                                 const std::string& owner,
                                 double startingBalance,
                                 double overdraftLimit)
{
    auto duplicate = std::find_if(accounts.begin(), accounts.end(),
        [&id](const std::shared_ptr<Account>& account)
        {
            return account->getId() == id;
        });

    if (duplicate != accounts.end())
        throw std::runtime_error("This account ID already exists.");

    accounts.push_back(std::make_shared<CheckingAccount>(
        id, owner, startingBalance, overdraftLimit));

    saveAccounts();
    logTransaction(id, "CREATE", startingBalance, "Checking account created");
}

void Bank::deposit(const std::string& id, double amount)
{
    auto account = findAccount(id);
    account->deposit(amount);

    saveAccounts();
    logTransaction(id, "DEPOSIT", amount, "Money deposited");
}

void Bank::withdraw(const std::string& id, double amount)
{
    auto account = findAccount(id);
    account->withdraw(amount);

    saveAccounts();
    logTransaction(id, "WITHDRAW", amount, "Money withdrawn");
}

void Bank::transfer(const std::string& fromId,
                    const std::string& toId,
                    double amount)
{
    if (fromId == toId)
        throw std::invalid_argument("Source and destination accounts cannot be the same.");

    if (amount <= 0)
        throw std::invalid_argument("Transfer amount must be greater than zero.");

    auto source = findAccount(fromId);
    auto destination = findAccount(toId);

    source->withdraw(amount);
    destination->deposit(amount);

    saveAccounts();
    logTransaction(fromId, toId, amount, "Transfer completed");
}

void Bank::displayAllAccounts() const
{
    if (accounts.empty())
    {
        std::cout << "No accounts are available.\n";
        return;
    }

    std::cout << "\n"
              << std::left
              << std::setw(12) << "ID"
              << std::setw(22) << "Owner"
              << std::setw(12) << "Type"
              << std::right
              << std::setw(12) << "Balance" << '\n';

    std::cout << std::string(58, '-') << '\n';
    std::cout << std::fixed << std::setprecision(2);

    for (const auto& account : accounts)
    {
        std::cout << std::left
                  << std::setw(12) << account->getId()
                  << std::setw(22) << account->getOwnerName()
                  << std::setw(12) << account->getType()
                  << std::right
                  << std::setw(12) << account->getBalance() << '\n';
    }
}

void Bank::searchByOwner(const std::string& ownerPart) const
{
    std::string wanted = ownerPart;
    std::transform(wanted.begin(), wanted.end(), wanted.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    bool found = false;

    for (const auto& account : accounts)
    {
        std::string owner = account->getOwnerName();
        std::transform(owner.begin(), owner.end(), owner.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

        if (owner.find(wanted) != std::string::npos)
        {
            std::cout << account->getId() << " - "
                      << account->getOwnerName() << " - "
                      << account->getType() << " - "
                      << std::fixed << std::setprecision(2)
                      << account->getBalance() << '\n';
            found = true;
        }
    }

    if (!found)
        std::cout << "No matching account owner was found.\n";
}

bool Bank::isEmpty() const
{
    return accounts.empty();
}

void Bank::logTransaction(const std::string& source,
                          const std::string& destinationOrOperation,
                          double amount,
                          const std::string& description) const
{
    std::ofstream file(transactionsFile, std::ios::app);
    if (!file)
        throw std::runtime_error("Could not write to the transaction log.");

    auto now = std::chrono::system_clock::now();
    std::time_t nowTime = std::chrono::system_clock::to_time_t(now);

    std::tm localTime{};
#ifdef _WIN32
    localtime_s(&localTime, &nowTime);
#else
    localtime_r(&nowTime, &localTime);
#endif

    file << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S") << '|'
         << source << '|'
         << destinationOrOperation << '|'
         << std::fixed << std::setprecision(2) << amount << '|'
         << description << '\n';
}
