#include "BankManager.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace bank {

namespace {

constexpr long long kMaxSingleTransactionCents = 100000000000LL; // $1,000,000,000.00

std::string trimCopy(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

std::string sanitizeField(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        if (c == '\\') {
            out += "\\\\";
        } else if (c == '|') {
            out += "\\p";
        } else if (c == '\n') {
            out += "\\n";
        } else if (c == '\r') {
            continue;
        } else {
            out.push_back(c);
        }
    }
    return out;
}

std::string unsanitizeField(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\\' && i + 1 < s.size()) {
            char next = s[i + 1];
            if (next == '\\') {
                out.push_back('\\');
                ++i;
            } else if (next == 'p') {
                out.push_back('|');
                ++i;
            } else if (next == 'n') {
                out.push_back('\n');
                ++i;
            } else {
                out.push_back(s[i]);
            }
        } else {
            out.push_back(s[i]);
        }
    }
    return out;
}

std::vector<std::string> splitPipeFields(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    for (char c : line) {
        if (c == '|') {
            fields.push_back(current);
            current.clear();
        } else {
            current.push_back(c);
        }
    }
    fields.push_back(current);
    return fields;
}

} // namespace

std::string BankManager::generateAccountNumber() {
    while (true) {
        std::string candidate = "ACC-" + std::to_string(nextAccountSeq_++);
        if (findAccount(candidate) == nullptr) {
            return candidate;
        }
    }
}

Account* BankManager::findAccountMutable(const std::string& accountNumber) {
    for (auto& acc : accounts_) {
        if (acc.accountNumber == accountNumber) {
            return &acc;
        }
    }
    return nullptr;
}

const Account* BankManager::findAccount(const std::string& accountNumber) const {
    for (const auto& acc : accounts_) {
        if (acc.accountNumber == accountNumber) {
            return &acc;
        }
    }
    return nullptr;
}

long long BankManager::totalHoldingsCents() const {
    long long total = 0;
    for (const auto& acc : accounts_) {
        total += acc.balanceCents;
    }
    return total;
}

OperationResult BankManager::createAccount(const std::string& holderName,
                                           AccountType type,
                                           long long initialDepositCents,
                                           std::string* outAccountNumber) {
    std::string cleanName = trimCopy(holderName);
    if (cleanName.empty()) {
        return {false, "Account holder name cannot be empty."};
    }
    if (initialDepositCents < 0 || initialDepositCents > kMaxSingleTransactionCents) {
        return {false, "Initial deposit must be between $0.00 and $1,000,000,000.00."};
    }

    Account acc;
    acc.accountNumber = generateAccountNumber();
    acc.holderName = cleanName;
    acc.type = type;
    acc.balanceCents = initialDepositCents;
    acc.createdAt = currentTimestamp();

    if (initialDepositCents > 0) {
        Transaction tx;
        tx.id = nextTransactionId_++;
        tx.timestamp = acc.createdAt;
        tx.type = TransactionType::Deposit;
        tx.amountCents = initialDepositCents;
        tx.balanceAfterCents = initialDepositCents;
        tx.note = "Opening deposit";
        acc.transactions.push_back(tx);
    }

    accounts_.push_back(acc);
    if (outAccountNumber) {
        *outAccountNumber = acc.accountNumber;
    }

    return {true, "Created " + accountTypeToString(type) + " account " + acc.accountNumber +
                      " for " + acc.holderName + " (" + formatCurrency(acc.balanceCents) + ")."};
}

OperationResult BankManager::closeAccount(const std::string& accountNumber) {
    auto it = std::find_if(accounts_.begin(), accounts_.end(), [&](const Account& a) {
        return a.accountNumber == accountNumber;
    });
    if (it == accounts_.end()) {
        return {false, "Account " + accountNumber + " not found."};
    }
    if (it->balanceCents != 0) {
        return {false, "Cannot close account " + accountNumber + " with non-zero balance (" +
                           formatCurrency(it->balanceCents) + "). Withdraw or transfer funds first."};
    }

    std::string name = it->holderName;
    accounts_.erase(it);
    return {true, "Closed account " + accountNumber + " (" + name + ")."};
}

OperationResult BankManager::deposit(const std::string& accountNumber,
                                     long long amountCents,
                                     const std::string& note) {
    Account* acc = findAccountMutable(accountNumber);
    if (!acc) {
        return {false, "Account " + accountNumber + " not found."};
    }
    if (amountCents <= 0 || amountCents > kMaxSingleTransactionCents) {
        return {false, "Deposit amount must be greater than $0.00."};
    }

    acc->balanceCents += amountCents;
    Transaction tx;
    tx.id = nextTransactionId_++;
    tx.timestamp = currentTimestamp();
    tx.type = TransactionType::Deposit;
    tx.amountCents = amountCents;
    tx.balanceAfterCents = acc->balanceCents;
    std::string cleanNote = trimCopy(note);
    tx.note = cleanNote.empty() ? "Cash/Check deposit" : cleanNote;
    acc->transactions.push_back(tx);

    return {true, "Deposited " + formatCurrency(amountCents) + " into " + accountNumber +
                      ". New balance: " + formatCurrency(acc->balanceCents) + "."};
}

OperationResult BankManager::withdraw(const std::string& accountNumber,
                                      long long amountCents,
                                      const std::string& note) {
    Account* acc = findAccountMutable(accountNumber);
    if (!acc) {
        return {false, "Account " + accountNumber + " not found."};
    }
    if (amountCents <= 0 || amountCents > kMaxSingleTransactionCents) {
        return {false, "Withdrawal amount must be greater than $0.00."};
    }
    if (amountCents > acc->balanceCents) {
        return {false, "Insufficient funds in " + accountNumber + ". Available: " +
                           formatCurrency(acc->balanceCents) + "."};
    }

    acc->balanceCents -= amountCents;
    Transaction tx;
    tx.id = nextTransactionId_++;
    tx.timestamp = currentTimestamp();
    tx.type = TransactionType::Withdrawal;
    tx.amountCents = amountCents;
    tx.balanceAfterCents = acc->balanceCents;
    std::string cleanNote = trimCopy(note);
    tx.note = cleanNote.empty() ? "Withdrawal" : cleanNote;
    acc->transactions.push_back(tx);

    return {true, "Withdrew " + formatCurrency(amountCents) + " from " + accountNumber +
                      ". New balance: " + formatCurrency(acc->balanceCents) + "."};
}

OperationResult BankManager::transfer(const std::string& fromAccountNumber,
                                      const std::string& toAccountNumber,
                                      long long amountCents,
                                      const std::string& note) {
    if (fromAccountNumber == toAccountNumber) {
        return {false, "Source and destination accounts must be different."};
    }

    Account* fromAcc = findAccountMutable(fromAccountNumber);
    if (!fromAcc) {
        return {false, "Source account " + fromAccountNumber + " not found."};
    }
    Account* toAcc = findAccountMutable(toAccountNumber);
    if (!toAcc) {
        return {false, "Destination account " + toAccountNumber + " not found."};
    }
    if (amountCents <= 0 || amountCents > kMaxSingleTransactionCents) {
        return {false, "Transfer amount must be greater than $0.00."};
    }
    if (amountCents > fromAcc->balanceCents) {
        return {false, "Insufficient funds in " + fromAccountNumber + ". Available: " +
                           formatCurrency(fromAcc->balanceCents) + "."};
    }

    std::string ts = currentTimestamp();
    std::string cleanNote = trimCopy(note);

    fromAcc->balanceCents -= amountCents;
    Transaction outTx;
    outTx.id = nextTransactionId_++;
    outTx.timestamp = ts;
    outTx.type = TransactionType::TransferOut;
    outTx.amountCents = amountCents;
    outTx.balanceAfterCents = fromAcc->balanceCents;
    outTx.note = "To " + toAccountNumber + (cleanNote.empty() ? "" : ": " + cleanNote);
    fromAcc->transactions.push_back(outTx);

    toAcc->balanceCents += amountCents;
    Transaction inTx;
    inTx.id = nextTransactionId_++;
    inTx.timestamp = ts;
    inTx.type = TransactionType::TransferIn;
    inTx.amountCents = amountCents;
    inTx.balanceAfterCents = toAcc->balanceCents;
    inTx.note = "From " + fromAccountNumber + (cleanNote.empty() ? "" : ": " + cleanNote);
    toAcc->transactions.push_back(inTx);

    return {true, "Transferred " + formatCurrency(amountCents) + " from " + fromAccountNumber +
                      " to " + toAccountNumber + "."};
}

OperationResult BankManager::saveToFile(const std::string& filePath) const {
    namespace fs = std::filesystem;
    std::error_code ec;
    fs::path p(filePath);
    if (p.has_parent_path()) {
        fs::create_directories(p.parent_path(), ec);
    }

    std::ofstream out(filePath, std::ios::trunc);
    if (!out.is_open()) {
        return {false, "Failed to open data file for writing: " + filePath};
    }

    out << "AMS_V1|" << nextAccountSeq_ << "|" << nextTransactionId_ << "\n";
    for (const auto& acc : accounts_) {
        out << "ACC|"
            << sanitizeField(acc.accountNumber) << "|"
            << sanitizeField(acc.holderName) << "|"
            << accountTypeToString(acc.type) << "|"
            << acc.balanceCents << "|"
            << sanitizeField(acc.createdAt) << "\n";

        for (const auto& tx : acc.transactions) {
            out << "TX|"
                << sanitizeField(acc.accountNumber) << "|"
                << tx.id << "|"
                << sanitizeField(tx.timestamp) << "|"
                << transactionTypeToString(tx.type) << "|"
                << tx.amountCents << "|"
                << tx.balanceAfterCents << "|"
                << sanitizeField(tx.note) << "\n";
        }
    }

    if (!out.good()) {
        return {false, "Error occurred while writing data file: " + filePath};
    }
    return {true, "Saved " + std::to_string(accounts_.size()) + " accounts."};
}

OperationResult BankManager::loadFromFile(const std::string& filePath) {
    std::ifstream in(filePath);
    if (!in.is_open()) {
        return {false, "Data file not found: " + filePath};
    }

    std::vector<Account> loadedAccounts;
    int loadedNextAccSeq = 1001;
    int loadedNextTxId = 1;

    std::string line;
    if (!std::getline(in, line)) {
        return {false, "Empty data file."};
    }

    auto header = splitPipeFields(line);
    if (header.size() < 3 || header[0] != "AMS_V1") {
        return {false, "Unrecognized data file format."};
    }

    try {
        loadedNextAccSeq = std::stoi(header[1]);
        loadedNextTxId = std::stoi(header[2]);
    } catch (...) {
        return {false, "Corrupted header in data file."};
    }

    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        auto fields = splitPipeFields(line);
        if (fields.empty()) {
            continue;
        }

        if (fields[0] == "ACC" && fields.size() >= 6) {
            Account acc;
            acc.accountNumber = unsanitizeField(fields[1]);
            acc.holderName = unsanitizeField(fields[2]);
            if (!accountTypeFromString(fields[3], acc.type)) {
                acc.type = AccountType::Checking;
            }
            try {
                acc.balanceCents = std::stoll(fields[4]);
            } catch (...) {
                return {false, "Corrupted account balance in data file."};
            }
            acc.createdAt = unsanitizeField(fields[5]);
            loadedAccounts.push_back(std::move(acc));
        } else if (fields[0] == "TX" && fields.size() >= 8) {
            std::string accNum = unsanitizeField(fields[1]);
            Account* target = nullptr;
            for (auto& a : loadedAccounts) {
                if (a.accountNumber == accNum) {
                    target = &a;
                    break;
                }
            }
            if (!target) {
                continue;
            }
            Transaction tx;
            try {
                tx.id = std::stoi(fields[2]);
                tx.timestamp = unsanitizeField(fields[3]);
                if (!transactionTypeFromString(fields[4], tx.type)) {
                    tx.type = TransactionType::Deposit;
                }
                tx.amountCents = std::stoll(fields[5]);
                tx.balanceAfterCents = std::stoll(fields[6]);
                tx.note = unsanitizeField(fields[7]);
            } catch (...) {
                return {false, "Corrupted transaction record in data file."};
            }
            target->transactions.push_back(std::move(tx));
        }
    }

    accounts_ = std::move(loadedAccounts);
    nextAccountSeq_ = loadedNextAccSeq;
    nextTransactionId_ = loadedNextTxId;
    return {true, "Loaded " + std::to_string(accounts_.size()) + " accounts."};
}

void BankManager::seedSampleData() {
    if (!accounts_.empty()) {
        return;
    }
    std::string a1, a2, a3;
    createAccount("Alice Johnson", AccountType::Checking, 245000, &a1);
    deposit(a1, 55000, "Payroll direct deposit");
    withdraw(a1, 12550, "Grocery & utilities");

    createAccount("Bob Martinez", AccountType::Savings, 820000, &a2);
    deposit(a2, 100000, "Quarterly savings");

    createAccount("Clara Chen", AccountType::Checking, 150000, &a3);
    transfer(a2, a3, 25000, "Shared rent split");
}

} // namespace bank
