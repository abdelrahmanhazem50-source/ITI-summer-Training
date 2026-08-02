#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>

class Account
{
protected:
    std::string id;
    std::string ownerName;
    double balance;

public:
    Account(const std::string& id, const std::string& ownerName, double balance);
    virtual ~Account() = default;

    std::string getId() const;
    std::string getOwnerName() const;
    double getBalance() const;

    void deposit(double amount);
    void withdraw(double amount);

    virtual std::string getType() const = 0;
    virtual bool canWithdraw(double amount) const = 0;
    virtual double getAccountRuleValue() const = 0;
};

#endif
