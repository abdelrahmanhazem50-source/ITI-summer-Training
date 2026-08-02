#include "Account.h"
#include <stdexcept>

Account::Account(const std::string& id,
                 const std::string& ownerName,
                 double balance)
    : id(id), ownerName(ownerName), balance(balance)
{
    if (id.empty())
        throw std::invalid_argument("Account ID cannot be empty.");

    if (ownerName.empty())
        throw std::invalid_argument("Owner name cannot be empty.");

    if (balance < 0)
        throw std::invalid_argument("Starting balance cannot be negative.");
}

std::string Account::getId() const
{
    return id;
}

std::string Account::getOwnerName() const
{
    return ownerName;
}

double Account::getBalance() const
{
    return balance;
}

void Account::deposit(double amount)
{
    if (amount <= 0)
        throw std::invalid_argument("Deposit amount must be greater than zero.");

    balance += amount;
}

void Account::withdraw(double amount)
{
    if (amount <= 0)
        throw std::invalid_argument("Withdrawal amount must be greater than zero.");

    if (!canWithdraw(amount))
        throw std::runtime_error("Withdrawal is not allowed by this account's rules.");

    balance -= amount;
}
