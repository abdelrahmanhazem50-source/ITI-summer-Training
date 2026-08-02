#ifndef CHECKING_ACCOUNT_H
#define CHECKING_ACCOUNT_H

#include "Account.h"

class CheckingAccount : public Account
{
private:
    double overdraftLimit;

public:
    CheckingAccount(const std::string& id,
                    const std::string& ownerName,
                    double balance,
                    double overdraftLimit = 500.0);

    std::string getType() const override;
    bool canWithdraw(double amount) const override;
    double getAccountRuleValue() const override;
};

#endif
