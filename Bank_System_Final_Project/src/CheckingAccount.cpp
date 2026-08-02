#include "CheckingAccount.h"
#include <stdexcept>

CheckingAccount::CheckingAccount(const std::string& id,
                                 const std::string& ownerName,
                                 double balance,
                                 double overdraftLimit)
    : Account(id, ownerName, balance), overdraftLimit(overdraftLimit)
{
    if (overdraftLimit < 0)
        throw std::invalid_argument("Overdraft limit cannot be negative.");
}

std::string CheckingAccount::getType() const
{
    return "Checking";
}

bool CheckingAccount::canWithdraw(double amount) const
{
    return balance - amount >= -overdraftLimit;
}

double CheckingAccount::getAccountRuleValue() const
{
    return overdraftLimit;
}
