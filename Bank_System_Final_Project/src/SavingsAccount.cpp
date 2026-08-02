#include "SavingsAccount.h"
#include <stdexcept>

SavingsAccount::SavingsAccount(const std::string& id,
                               const std::string& ownerName,
                               double balance,
                               double minimumBalance)
    : Account(id, ownerName, balance), minimumBalance(minimumBalance)
{
    if (minimumBalance < 0)
        throw std::invalid_argument("Minimum balance cannot be negative.");

    if (balance < minimumBalance)
        throw std::invalid_argument("Starting balance is below the minimum balance.");
}

std::string SavingsAccount::getType() const
{
    return "Savings";
}

bool SavingsAccount::canWithdraw(double amount) const
{
    return balance - amount >= minimumBalance;
}

double SavingsAccount::getAccountRuleValue() const
{
    return minimumBalance;
}
