#ifndef SAVINGS_ACCOUNT_H
#define SAVINGS_ACCOUNT_H

#include "Account.h"

class SavingsAccount : public Account
{
private:
    double minimumBalance;

public:
    SavingsAccount(const std::string& id,
                   const std::string& ownerName,
                   double balance,
                   double minimumBalance = 100.0);

    std::string getType() const override;
    bool canWithdraw(double amount) const override;
    double getAccountRuleValue() const override;
};

#endif
