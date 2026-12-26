#include "Account.h"

#include <cctype>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace bank {

std::string transactionTypeToString(TransactionType type) {
    switch (type) {
        case TransactionType::Deposit:     return "Deposit";
        case TransactionType::Withdrawal:  return "Withdrawal";
        case TransactionType::TransferIn:  return "Transfer In";
        case TransactionType::TransferOut: return "Transfer Out";
    }
    return "Deposit";
}

bool transactionTypeFromString(const std::string& str, TransactionType& out) {
    if (str == "Deposit") { out = TransactionType::Deposit; return true; }
    if (str == "Withdrawal") { out = TransactionType::Withdrawal; return true; }
    if (str == "Transfer In") { out = TransactionType::TransferIn; return true; }
    if (str == "Transfer Out") { out = TransactionType::TransferOut; return true; }
    return false;
}

std::string accountTypeToString(AccountType type) {
    switch (type) {
        case AccountType::Checking: return "Checking";
        case AccountType::Savings:  return "Savings";
    }
    return "Checking";
}

bool accountTypeFromString(const std::string& str, AccountType& out) {
    if (str == "Checking") { out = AccountType::Checking; return true; }
    if (str == "Savings") { out = AccountType::Savings; return true; }
    return false;
}

std::string formatCurrency(long long cents) {
    bool negative = cents < 0;
    unsigned long long absCents = negative
        ? static_cast<unsigned long long>(-(cents + 1)) + 1ULL
        : static_cast<unsigned long long>(cents);

    unsigned long long dollars = absCents / 100ULL;
    unsigned long long remCents = absCents % 100ULL;

    std::string dollarStr = std::to_string(dollars);
    std::string withCommas;
    withCommas.reserve(dollarStr.size() + dollarStr.size() / 3);
    int count = 0;
    for (auto it = dollarStr.rbegin(); it != dollarStr.rend(); ++it) {
        if (count > 0 && count % 3 == 0) {
            withCommas.push_back(',');
        }
        withCommas.push_back(*it);
        ++count;
    }
    std::string formattedDollars(withCommas.rbegin(), withCommas.rend());

    std::ostringstream oss;
    if (negative) {
        oss << '-';
    }
    oss << '$' << formattedDollars << '.' << std::setw(2) << std::setfill('0') << remCents;
    return oss.str();
}

bool parseCurrencyInput(const std::string& input, long long& outCents) {
    // Trim whitespace
    size_t start = 0;
    while (start < input.size() && std::isspace(static_cast<unsigned char>(input[start]))) {
        ++start;
    }
    size_t end = input.size();
    while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
        --end;
    }
    if (start == end) {
        return false;
    }

    std::string cleaned;
    cleaned.reserve(end - start);
    for (size_t i = start; i < end; ++i) {
        char c = input[i];
        if (c == '$' || c == ',') {
            continue;
        }
        cleaned.push_back(c);
    }

    if (cleaned.empty() || cleaned[0] == '-' || cleaned[0] == '+') {
        return false;
    }

    size_t dotPos = cleaned.find('.');
    std::string wholePart = (dotPos == std::string::npos) ? cleaned : cleaned.substr(0, dotPos);
    std::string fracPart = (dotPos == std::string::npos) ? "" : cleaned.substr(dotPos + 1);

    if (dotPos != std::string::npos && fracPart.find('.') != std::string::npos) {
        return false; // Multiple dots
    }
    if (wholePart.empty() && fracPart.empty()) {
        return false;
    }
    if (fracPart.size() > 2) {
        return false; // More than 2 decimal places
    }

    for (char c : wholePart) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    for (char c : fracPart) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }

    long long dollars = 0;
    if (!wholePart.empty()) {
        // Guard against overflow (cap at $1,000,000,000.00 -> 10^9 dollars)
        if (wholePart.size() > 10) {
            return false;
        }
        try {
            dollars = std::stoll(wholePart);
        } catch (...) {
            return false;
        }
        if (dollars > 1000000000LL) {
            return false;
        }
    }

    long long cents = 0;
    if (fracPart.size() == 1) {
        cents = (fracPart[0] - '0') * 10;
    } else if (fracPart.size() == 2) {
        cents = (fracPart[0] - '0') * 10 + (fracPart[1] - '0');
    }

    long long total = dollars * 100LL + cents;
    if (total > 100000000000LL) { // $1B max single amount
        return false;
    }

    outCents = total;
    return true;
}

std::string currentTimestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tmBuf{};
#ifdef _WIN32
    localtime_s(&tmBuf, &t);
#else
    localtime_r(&t, &tmBuf);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tmBuf, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

} // namespace bank
