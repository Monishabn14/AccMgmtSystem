#pragma once

#include "Account.h"
#include <string>
#include <vector>

namespace bank {

class BankManager {
public:
    BankManager() = default;

    // Account management
    OperationResult createAccount(const std::string& holderName,
                                  AccountType type,
                                  long long initialDepositCents,
                                  std::string* outAccountNumber = nullptr);

    OperationResult closeAccount(const std::string& accountNumber);

    // Transactions
    OperationResult deposit(const std::string& accountNumber,
                            long long amountCents,
                            const std::string& note = "");

    OperationResult withdraw(const std::string& accountNumber,
                             long long amountCents,
                             const std::string& note = "");

    OperationResult transfer(const std::string& fromAccountNumber,
                             const std::string& toAccountNumber,
                             long long amountCents,
                             const std::string& note = "");

    // Queries
    const std::vector<Account>& accounts() const { return accounts_; }
    const Account* findAccount(const std::string& accountNumber) const;
    long long totalHoldingsCents() const;

    // Persistence
    OperationResult saveToFile(const std::string& filePath) const;
    OperationResult loadFromFile(const std::string& filePath);

    // Seeds initial sample accounts if empty
    void seedSampleData();

private:
    Account* findAccountMutable(const std::string& accountNumber);
    std::string generateAccountNumber();

    std::vector<Account> accounts_;
    int nextAccountSeq_ = 1001;
    int nextTransactionId_ = 1;
};

} // namespace bank
