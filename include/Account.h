#pragma once

#include <string>
#include <vector>

namespace bank {

enum class TransactionType {
    Deposit,
    Withdrawal,
    TransferIn,
    TransferOut
};

struct Transaction {
    int id = 0;
    std::string timestamp;
    TransactionType type = TransactionType::Deposit;
    long long amountCents = 0;
    long long balanceAfterCents = 0;
    std::string note;
};

enum class AccountType {
    Checking,
    Savings
};

struct Account {
    std::string accountNumber;
    std::string holderName;
    AccountType type = AccountType::Checking;
    long long balanceCents = 0;
    std::string createdAt;
    std::vector<Transaction> transactions;
};

struct OperationResult {
    bool ok = false;
    std::string message;
};

std::string transactionTypeToString(TransactionType type);
bool transactionTypeFromString(const std::string& str, TransactionType& out);

std::string accountTypeToString(AccountType type);
bool accountTypeFromString(const std::string& str, AccountType& out);

// Formats cents as "$1,234.56" (or "-$1,234.56")
std::string formatCurrency(long long cents);

// Parses user input like "100", "100.5", "$1,234.56" into cents.
// Returns false if invalid, negative, or more than 2 decimal places.
bool parseCurrencyInput(const std::string& input, long long& outCents);

// Returns current local timestamp as "YYYY-MM-DD HH:MM:SS"
std::string currentTimestamp();

} // namespace bank
