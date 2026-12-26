#include "Account.h"
#include "BankManager.h"

#include <cassert>
#include <cstdio>
#include <filesystem>
#include <iostream>
#include <string>

using namespace bank;

static void testCurrencyParsingAndFormatting() {
    long long cents = 0;
    assert(parseCurrencyInput("100", cents) && cents == 10000);
    assert(parseCurrencyInput("$1,234.56", cents) && cents == 123456);
    assert(parseCurrencyInput("0.5", cents) && cents == 50);
    assert(parseCurrencyInput(".75", cents) && cents == 75);
    assert(parseCurrencyInput("  250.00  ", cents) && cents == 25000);

    assert(!parseCurrencyInput("", cents));
    assert(!parseCurrencyInput("-50", cents));
    assert(!parseCurrencyInput("+50", cents));
    assert(!parseCurrencyInput("12.345", cents));
    assert(!parseCurrencyInput("abc", cents));
    assert(!parseCurrencyInput("12.3.4", cents));

    assert(formatCurrency(0) == "$0.00");
    assert(formatCurrency(123456) == "$1,234.56");
    assert(formatCurrency(-500) == "-$5.00");
}

static void testAccountLifecycleAndTransactions() {
    BankManager bm;

    // Empty name rejected
    auto res = bm.createAccount("   ", AccountType::Checking, 1000);
    assert(!res.ok);

    // Negative initial deposit rejected
    res = bm.createAccount("Alice", AccountType::Checking, -100);
    assert(!res.ok);

    // Valid account creation
    std::string acc1, acc2;
    res = bm.createAccount("Alice Johnson", AccountType::Checking, 100000, &acc1);
    assert(res.ok);
    res = bm.createAccount("Bob Smith", AccountType::Savings, 50000, &acc2);
    assert(res.ok);

    assert(bm.accounts().size() == 2);
    assert(bm.totalHoldingsCents() == 150000);

    // Deposit
    res = bm.deposit(acc1, 25000, "Paycheck");
    assert(res.ok);
    assert(bm.findAccount(acc1)->balanceCents == 125000);

    // Invalid deposit
    res = bm.deposit(acc1, 0, "Zero");
    assert(!res.ok);

    // Withdraw valid
    res = bm.withdraw(acc1, 25000, "ATM");
    assert(res.ok);
    assert(bm.findAccount(acc1)->balanceCents == 100000);

    // Withdraw overdraft rejected
    res = bm.withdraw(acc1, 200000, "Too much");
    assert(!res.ok);
    assert(bm.findAccount(acc1)->balanceCents == 100000);

    // Transfer valid
    res = bm.transfer(acc1, acc2, 30000, "Rent");
    assert(res.ok);
    assert(bm.findAccount(acc1)->balanceCents == 70000);
    assert(bm.findAccount(acc2)->balanceCents == 80000);
    assert(bm.totalHoldingsCents() == 150000);

    // Transfer to self rejected
    res = bm.transfer(acc1, acc1, 1000, "Self");
    assert(!res.ok);

    // Transfer overdraft rejected
    res = bm.transfer(acc1, acc2, 999999, "Overdraft");
    assert(!res.ok);
    assert(bm.findAccount(acc1)->balanceCents == 70000);
    assert(bm.findAccount(acc2)->balanceCents == 80000);

    // Close account with balance rejected
    res = bm.closeAccount(acc1);
    assert(!res.ok);

    // Withdraw remaining balance and close
    res = bm.withdraw(acc1, 70000, "Close out");
    assert(res.ok);
    res = bm.closeAccount(acc1);
    assert(res.ok);
    assert(bm.findAccount(acc1) == nullptr);
    assert(bm.accounts().size() == 1);
}

static void testPersistenceRoundTrip() {
    std::string tempPath = "test_bank_data_tmp.db";
    std::filesystem::remove(tempPath);

    BankManager original;
    std::string a1, a2;
    assert(original.createAccount("Carol | VIP", AccountType::Savings, 45000, &a1).ok);
    assert(original.createAccount("Dave\\Test", AccountType::Checking, 12000, &a2).ok);
    assert(original.transfer(a1, a2, 5000, "Gift | Note").ok);

    assert(original.saveToFile(tempPath).ok);

    BankManager loaded;
    assert(loaded.loadFromFile(tempPath).ok);
    assert(loaded.accounts().size() == 2);
    assert(loaded.findAccount(a1)->holderName == "Carol | VIP");
    assert(loaded.findAccount(a1)->balanceCents == 40000);
    assert(loaded.findAccount(a2)->holderName == "Dave\\Test");
    assert(loaded.findAccount(a2)->balanceCents == 17000);
    assert(loaded.findAccount(a1)->transactions.size() == 2);
    assert(loaded.findAccount(a2)->transactions.size() == 2);

    std::filesystem::remove(tempPath);
}

int main() {
    testCurrencyParsingAndFormatting();
    testAccountLifecycleAndTransactions();
    testPersistenceRoundTrip();
    std::cout << "All BankManager unit tests passed successfully!\n";
    return 0;
}
