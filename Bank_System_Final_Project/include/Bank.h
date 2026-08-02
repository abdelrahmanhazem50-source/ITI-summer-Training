#ifndef BANK_H
#define BANK_H

#include "Account.h"
#include <memory>
#include <string>
#include <vector>

class Bank
{
private:
    std::vector<std::shared_ptr<Account>> accounts;
    std::string accountsFile;
    std::string transactionsFile;

    std::shared_ptr<Account> findAccount(const std::string& id) const;
    void logTransaction(const std::string& source,
                        const std::string& destinationOrOperation,
                        double amount,
                        const std::string& description) const;

public:
    Bank(const std::string& accountsFile,
         const std::string& transactionsFile);

    void loadAccounts();
    void saveAccounts() const;

    void createSavingsAccount(const std::string& id,
                              const std::string& owner,
                              double startingBalance,
                              double minimumBalance);

    void createCheckingAccount(const std::string& id,
                               const std::string& owner,
                               double startingBalance,
                               double overdraftLimit);

    void deposit(const std::string& id, double amount);
    void withdraw(const std::string& id, double amount);
    void transfer(const std::string& fromId,
                  const std::string& toId,
                  double amount);

    void displayAllAccounts() const;
    void searchByOwner(const std::string& ownerPart) const;
    bool isEmpty() const;
};

#endif
