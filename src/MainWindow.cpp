#include "MainWindow.h"

#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/fl_ask.H>

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>

namespace bank {

namespace {

const Fl_Color kBgColor          = fl_rgb_color(242, 245, 249);
const Fl_Color kHeaderColor      = fl_rgb_color(22, 40, 72);
const Fl_Color kCardColor        = fl_rgb_color(255, 255, 255);
const Fl_Color kPrimaryBlue      = fl_rgb_color(37, 99, 235);
const Fl_Color kEmeraldGreen     = fl_rgb_color(16, 135, 87);
const Fl_Color kCoralRed         = fl_rgb_color(198, 48, 48);
const Fl_Color kMutedText        = fl_rgb_color(95, 108, 128);
const Fl_Color kDarkText         = fl_rgb_color(24, 34, 52);
const Fl_Color kQuickBtnBg       = fl_rgb_color(230, 236, 245);
const Fl_Color kStatusOkBg       = fl_rgb_color(232, 246, 239);
const Fl_Color kStatusErrBg      = fl_rgb_color(253, 236, 236);

std::string toLowerCopy(const std::string& s) {
    std::string out = s;
    for (char& c : out) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return out;
}

std::string truncateText(const std::string& s, size_t maxLen) {
    if (s.size() <= maxLen) {
        return s;
    }
    if (maxLen <= 3) {
        return s.substr(0, maxLen);
    }
    return s.substr(0, maxLen - 3) + "...";
}

} // namespace

MainWindow::MainWindow(BankManager& manager, const std::string& dataFilePath)
    : manager_(manager), dataFilePath_(dataFilePath) {
    buildUi();
    std::string initialAcc;
    if (!manager_.accounts().empty()) {
        initialAcc = manager_.accounts().front().accountNumber;
    }
    refreshAll(initialAcc);
    setStatus("Ready. Select an account or create a new one.", false);
}

MainWindow::~MainWindow() {
    delete window_;
}

void MainWindow::show(int argc, char** argv) {
    window_->show(argc, argv);
}

void MainWindow::buildUi() {
    Fl::scheme("gtk+");

    window_ = new Fl_Double_Window(980, 660, "Account Management System");
    window_->color(kBgColor);
    window_->size_range(860, 580);

    // --- Header Bar ---
    headerGroup_ = new Fl_Group(0, 0, 980, 58);
    headerGroup_->box(FL_FLAT_BOX);
    headerGroup_->color(kHeaderColor);

    titleBox_ = new Fl_Box(20, 10, 420, 38, "Account Management System");
    titleBox_->labelfont(FL_HELVETICA_BOLD);
    titleBox_->labelsize(20);
    titleBox_->labelcolor(FL_WHITE);
    titleBox_->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    summaryBox_ = new Fl_Box(450, 14, 510, 30, "");
    summaryBox_->labelfont(FL_HELVETICA);
    summaryBox_->labelsize(13);
    summaryBox_->labelcolor(fl_rgb_color(205, 220, 245));
    summaryBox_->align(FL_ALIGN_RIGHT | FL_ALIGN_INSIDE);

    headerGroup_->resizable(nullptr);
    headerGroup_->end();

    // --- Left Panel: Account Directory ---
    leftPanel_ = new Fl_Group(16, 72, 300, 536);
    leftPanel_->box(FL_FLAT_BOX);
    leftPanel_->color(kBgColor);

    Fl_Box* dirLabel = new Fl_Box(16, 72, 300, 22, "Accounts");
    dirLabel->labelfont(FL_HELVETICA_BOLD);
    dirLabel->labelsize(14);
    dirLabel->labelcolor(kDarkText);
    dirLabel->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    searchInput_ = new Fl_Input(16, 98, 300, 30);
    searchInput_->tooltip("Filter by account number or holder name");
    searchInput_->when(FL_WHEN_CHANGED);
    searchInput_->callback(onSearchChanged, this);
    searchInput_->textsize(13);

    accountBrowser_ = new Fl_Hold_Browser(16, 136, 300, 424);
    accountBrowser_->box(FL_BORDER_BOX);
    accountBrowser_->color(kCardColor);
    accountBrowser_->textfont(FL_HELVETICA);
    accountBrowser_->textsize(13);
    accountBrowser_->selection_color(fl_rgb_color(219, 234, 254));
    accountBrowser_->callback(onAccountSelected, this);

    newAccountBtn_ = new Fl_Button(16, 570, 144, 36, "+ New Account");
    newAccountBtn_->color(kPrimaryBlue);
    newAccountBtn_->labelcolor(FL_WHITE);
    newAccountBtn_->labelfont(FL_HELVETICA_BOLD);
    newAccountBtn_->labelsize(13);
    newAccountBtn_->callback(onNewAccountClicked, this);

    closeAccountBtn_ = new Fl_Button(172, 570, 144, 36, "Close Account");
    closeAccountBtn_->color(kCoralRed);
    closeAccountBtn_->labelcolor(FL_WHITE);
    closeAccountBtn_->labelfont(FL_HELVETICA_BOLD);
    closeAccountBtn_->labelsize(13);
    closeAccountBtn_->callback(onCloseAccountClicked, this);

    leftPanel_->resizable(accountBrowser_);
    leftPanel_->end();

    // --- Right Panel: Account Workspace ---
    rightPanel_ = new Fl_Group(332, 72, 632, 536);
    rightPanel_->box(FL_FLAT_BOX);
    rightPanel_->color(kBgColor);

    // Account Summary Card
    cardGroup_ = new Fl_Group(332, 72, 632, 92);
    cardGroup_->box(FL_BORDER_BOX);
    cardGroup_->color(kCardColor);

    holderNameBox_ = new Fl_Box(348, 84, 360, 30, "No Account Selected");
    holderNameBox_->labelfont(FL_HELVETICA_BOLD);
    holderNameBox_->labelsize(19);
    holderNameBox_->labelcolor(kDarkText);
    holderNameBox_->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    accountMetaBox_ = new Fl_Box(348, 118, 360, 26, "");
    accountMetaBox_->labelfont(FL_HELVETICA);
    accountMetaBox_->labelsize(12);
    accountMetaBox_->labelcolor(kMutedText);
    accountMetaBox_->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    Fl_Box* balTitle = new Fl_Box(720, 82, 228, 20, "CURRENT BALANCE");
    balTitle->labelfont(FL_HELVETICA_BOLD);
    balTitle->labelsize(11);
    balTitle->labelcolor(kMutedText);
    balTitle->align(FL_ALIGN_RIGHT | FL_ALIGN_INSIDE);

    balanceValueBox_ = new Fl_Box(710, 104, 238, 42, "$0.00");
    balanceValueBox_->labelfont(FL_HELVETICA_BOLD);
    balanceValueBox_->labelsize(26);
    balanceValueBox_->labelcolor(kEmeraldGreen);
    balanceValueBox_->align(FL_ALIGN_RIGHT | FL_ALIGN_INSIDE);

    cardGroup_->resizable(holderNameBox_);
    cardGroup_->end();

    // Action Tabs (Deposit/Withdraw & Transfer)
    actionTabs_ = new Fl_Tabs(332, 176, 632, 152);
    actionTabs_->box(FL_BORDER_BOX);
    actionTabs_->selection_color(kCardColor);

    // Tab 1: Deposit / Withdraw
    depositWithdrawTab_ = new Fl_Group(332, 202, 632, 126, "  Deposit / Withdraw  ");
    depositWithdrawTab_->box(FL_FLAT_BOX);
    depositWithdrawTab_->color(kCardColor);
    depositWithdrawTab_->labelfont(FL_HELVETICA_BOLD);
    depositWithdrawTab_->labelsize(13);

    dwAmountInput_ = new Fl_Input(412, 218, 170, 32, "Amount ($):");
    dwAmountInput_->labelsize(13);
    dwAmountInput_->textsize(14);

    quick50Btn_ = new Fl_Button(594, 218, 56, 32, "$50");
    quick50Btn_->color(kQuickBtnBg);
    quick50Btn_->labelsize(12);
    quick50Btn_->callback(onQuickAmountClicked, this);

    quick100Btn_ = new Fl_Button(656, 218, 60, 32, "$100");
    quick100Btn_->color(kQuickBtnBg);
    quick100Btn_->labelsize(12);
    quick100Btn_->callback(onQuickAmountClicked, this);

    quick500Btn_ = new Fl_Button(722, 218, 60, 32, "$500");
    quick500Btn_->color(kQuickBtnBg);
    quick500Btn_->labelsize(12);
    quick500Btn_->callback(onQuickAmountClicked, this);

    dwNoteInput_ = new Fl_Input(412, 262, 370, 32, "Note:");
    dwNoteInput_->labelsize(13);
    dwNoteInput_->textsize(13);

    depositBtn_ = new Fl_Button(800, 218, 146, 34, "Deposit");
    depositBtn_->color(kEmeraldGreen);
    depositBtn_->labelcolor(FL_WHITE);
    depositBtn_->labelfont(FL_HELVETICA_BOLD);
    depositBtn_->labelsize(13);
    depositBtn_->callback(onDepositClicked, this);

    withdrawBtn_ = new Fl_Button(800, 260, 146, 34, "Withdraw");
    withdrawBtn_->color(kCoralRed);
    withdrawBtn_->labelcolor(FL_WHITE);
    withdrawBtn_->labelfont(FL_HELVETICA_BOLD);
    withdrawBtn_->labelsize(13);
    withdrawBtn_->callback(onWithdrawClicked, this);

    depositWithdrawTab_->end();

    // Tab 2: Transfer Funds
    transferTab_ = new Fl_Group(332, 202, 632, 126, "  Transfer Funds  ");
    transferTab_->box(FL_FLAT_BOX);
    transferTab_->color(kCardColor);
    transferTab_->labelfont(FL_HELVETICA_BOLD);
    transferTab_->labelsize(13);

    transferTargetChoice_ = new Fl_Choice(432, 218, 350, 32, "To Account:");
    transferTargetChoice_->labelsize(13);
    transferTargetChoice_->textsize(13);

    transferAmountInput_ = new Fl_Input(432, 262, 150, 32, "Amount ($):");
    transferAmountInput_->labelsize(13);
    transferAmountInput_->textsize(14);

    transferNoteInput_ = new Fl_Input(632, 262, 150, 32, "Note:");
    transferNoteInput_->labelsize(13);
    transferNoteInput_->textsize(13);

    transferBtn_ = new Fl_Button(800, 236, 146, 40, "Transfer Funds");
    transferBtn_->color(kPrimaryBlue);
    transferBtn_->labelcolor(FL_WHITE);
    transferBtn_->labelfont(FL_HELVETICA_BOLD);
    transferBtn_->labelsize(13);
    transferBtn_->callback(onTransferClicked, this);

    transferTab_->end();
    actionTabs_->end();

    // Transaction History Section
    historyTitleBox_ = new Fl_Box(332, 340, 632, 22, "Transaction History");
    historyTitleBox_->labelfont(FL_HELVETICA_BOLD);
    historyTitleBox_->labelsize(14);
    historyTitleBox_->labelcolor(kDarkText);
    historyTitleBox_->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    historyHeaderBox_ = new Fl_Box(332, 364, 632, 24,
        " Date & Time          Type           Amount        Balance       Note");
    historyHeaderBox_->box(FL_BORDER_BOX);
    historyHeaderBox_->color(fl_rgb_color(233, 238, 246));
    historyHeaderBox_->labelfont(FL_COURIER_BOLD);
    historyHeaderBox_->labelsize(12);
    historyHeaderBox_->labelcolor(kDarkText);
    historyHeaderBox_->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    historyBrowser_ = new Fl_Hold_Browser(332, 388, 632, 218);
    historyBrowser_->box(FL_BORDER_BOX);
    historyBrowser_->color(kCardColor);
    historyBrowser_->textfont(FL_COURIER);
    historyBrowser_->textsize(12);
    historyBrowser_->selection_color(fl_rgb_color(235, 242, 252));

    rightPanel_->resizable(historyBrowser_);
    rightPanel_->end();

    // --- Status Bar ---
    statusBox_ = new Fl_Box(16, 618, 948, 30, "Ready.");
    statusBox_->box(FL_BORDER_BOX);
    statusBox_->color(kStatusOkBg);
    statusBox_->labelfont(FL_HELVETICA);
    statusBox_->labelsize(13);
    statusBox_->labelcolor(kDarkText);
    statusBox_->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

    window_->resizable(rightPanel_);
    window_->end();
}

void MainWindow::refreshAll(const std::string& selectAccountNumber) {
    std::ostringstream oss;
    oss << "Accounts: " << manager_.accounts().size()
        << "   |   Total Holdings: " << formatCurrency(manager_.totalHoldingsCents());
    summaryBox_->copy_label(oss.str().c_str());

    refreshAccountList(selectAccountNumber);
    refreshSelectedAccountDetails();
    refreshTransferTargets();
}

void MainWindow::refreshAccountList(const std::string& selectAccountNumber) {
    std::string targetAcc = selectAccountNumber.empty() ? selectedAccountNumber() : selectAccountNumber;
    std::string query = toLowerCopy(searchInput_->value() ? searchInput_->value() : "");

    accountBrowser_->clear();
    displayedAccountNumbers_.clear();

    int indexToSelect = 0;
    for (const auto& acc : manager_.accounts()) {
        std::string haystack = toLowerCopy(acc.accountNumber + " " + acc.holderName + " " +
                                           accountTypeToString(acc.type));
        if (!query.empty() && haystack.find(query) == std::string::npos) {
            continue;
        }

        displayedAccountNumbers_.push_back(acc.accountNumber);
        std::string row = acc.accountNumber + "  |  " + acc.holderName +
                          "  (" + formatCurrency(acc.balanceCents) + ")";
        accountBrowser_->add(row.c_str());

        if (acc.accountNumber == targetAcc) {
            indexToSelect = static_cast<int>(displayedAccountNumbers_.size());
        }
    }

    if (indexToSelect == 0 && !displayedAccountNumbers_.empty()) {
        indexToSelect = 1;
    }
    if (indexToSelect > 0) {
        accountBrowser_->select(indexToSelect);
    }
}

void MainWindow::refreshSelectedAccountDetails() {
    std::string accNum = selectedAccountNumber();
    const Account* acc = accNum.empty() ? nullptr : manager_.findAccount(accNum);

    historyBrowser_->clear();

    if (!acc) {
        holderNameBox_->copy_label("No Account Selected");
        accountMetaBox_->copy_label("Create or select an account from the left panel.");
        balanceValueBox_->copy_label("$0.00");
        balanceValueBox_->labelcolor(kMutedText);
        historyTitleBox_->copy_label("Transaction History");
        depositBtn_->deactivate();
        withdrawBtn_->deactivate();
        closeAccountBtn_->deactivate();
        return;
    }

    depositBtn_->activate();
    withdrawBtn_->activate();
    closeAccountBtn_->activate();

    holderNameBox_->copy_label(acc->holderName.c_str());

    std::string meta = acc->accountNumber + "  |  " + accountTypeToString(acc->type) +
                       "  |  Opened " + acc->createdAt;
    accountMetaBox_->copy_label(meta.c_str());

    std::string balStr = formatCurrency(acc->balanceCents);
    balanceValueBox_->copy_label(balStr.c_str());
    balanceValueBox_->labelcolor(acc->balanceCents > 0 ? kEmeraldGreen : kDarkText);
    balanceValueBox_->redraw();

    std::string histTitle = "Transaction History (" + std::to_string(acc->transactions.size()) + ")";
    historyTitleBox_->copy_label(histTitle.c_str());

    // Show newest transactions first
    for (auto it = acc->transactions.rbegin(); it != acc->transactions.rend(); ++it) {
        const Transaction& tx = *it;
        bool isCredit = (tx.type == TransactionType::Deposit || tx.type == TransactionType::TransferIn);
        std::string signAmt = (isCredit ? "+" : "-") + formatCurrency(tx.amountCents);
        std::string balAfter = formatCurrency(tx.balanceAfterCents);

        std::ostringstream row;
        row << " "
            << std::left << std::setw(20) << tx.timestamp << " "
            << std::left << std::setw(13) << transactionTypeToString(tx.type) << " "
            << std::right << std::setw(12) << signAmt << "  "
            << std::right << std::setw(12) << balAfter << "  "
            << truncateText(tx.note, 28);
        historyBrowser_->add(row.str().c_str());
    }
}

void MainWindow::refreshTransferTargets() {
    std::string current = selectedAccountNumber();
    transferTargetChoice_->clear();
    transferTargetNumbers_.clear();

    for (const auto& acc : manager_.accounts()) {
        if (acc.accountNumber == current) {
            continue;
        }
        transferTargetNumbers_.push_back(acc.accountNumber);
        std::string label = acc.accountNumber + " - " + acc.holderName +
                            " (" + formatCurrency(acc.balanceCents) + ")";
        transferTargetChoice_->add(label.c_str());
    }

    if (!transferTargetNumbers_.empty() && !current.empty()) {
        transferTargetChoice_->value(0);
        transferTargetChoice_->activate();
        transferBtn_->activate();
    } else {
        transferTargetChoice_->add("(No other accounts available)");
        transferTargetChoice_->value(0);
        transferTargetChoice_->deactivate();
        transferBtn_->deactivate();
    }
}

void MainWindow::setStatus(const std::string& message, bool isError) {
    statusBox_->copy_label((" " + message).c_str());
    statusBox_->color(isError ? kStatusErrBg : kStatusOkBg);
    statusBox_->labelcolor(isError ? kCoralRed : kDarkText);
    statusBox_->redraw();
}

void MainWindow::persist() {
    OperationResult res = manager_.saveToFile(dataFilePath_);
    if (!res.ok) {
        setStatus(res.message, true);
    }
}

std::string MainWindow::selectedAccountNumber() const {
    int line = accountBrowser_->value();
    if (line <= 0 || line > static_cast<int>(displayedAccountNumbers_.size())) {
        return "";
    }
    return displayedAccountNumbers_[static_cast<size_t>(line - 1)];
}

void MainWindow::onSearchChanged(Fl_Widget*, void* data) {
    auto* self = static_cast<MainWindow*>(data);
    self->refreshAccountList();
    self->refreshSelectedAccountDetails();
    self->refreshTransferTargets();
}

void MainWindow::onAccountSelected(Fl_Widget*, void* data) {
    auto* self = static_cast<MainWindow*>(data);
    self->refreshSelectedAccountDetails();
    self->refreshTransferTargets();
}

void MainWindow::onNewAccountClicked(Fl_Widget*, void* data) {
    static_cast<MainWindow*>(data)->handleNewAccount();
}

void MainWindow::onCloseAccountClicked(Fl_Widget*, void* data) {
    static_cast<MainWindow*>(data)->handleCloseAccount();
}

void MainWindow::onDepositClicked(Fl_Widget*, void* data) {
    static_cast<MainWindow*>(data)->handleDeposit();
}

void MainWindow::onWithdrawClicked(Fl_Widget*, void* data) {
    static_cast<MainWindow*>(data)->handleWithdraw();
}

void MainWindow::onTransferClicked(Fl_Widget*, void* data) {
    static_cast<MainWindow*>(data)->handleTransfer();
}

void MainWindow::onQuickAmountClicked(Fl_Widget* w, void* data) {
    auto* self = static_cast<MainWindow*>(data);
    if (w == self->quick50Btn_) {
        self->handleQuickAmount("50.00");
    } else if (w == self->quick100Btn_) {
        self->handleQuickAmount("100.00");
    } else if (w == self->quick500Btn_) {
        self->handleQuickAmount("500.00");
    }
}

void MainWindow::handleQuickAmount(const char* amountText) {
    dwAmountInput_->value(amountText);
    dwAmountInput_->take_focus();
}

void MainWindow::handleNewAccount() {
    struct DialogState {
        bool submitted = false;
        bool closed = false;
    } state;

    Fl_Window dialog(400, 240, "Create New Account");
    dialog.set_modal();
    dialog.color(kBgColor);

    Fl_Input nameInput(140, 24, 236, 30, "Holder Name:");
    nameInput.labelsize(13);

    Fl_Choice typeChoice(140, 68, 236, 30, "Account Type:");
    typeChoice.labelsize(13);
    typeChoice.add("Checking");
    typeChoice.add("Savings");
    typeChoice.value(0);

    Fl_Input depositInput(140, 112, 236, 30, "Initial Deposit ($):");
    depositInput.labelsize(13);
    depositInput.value("0.00");

    Fl_Button createBtn(140, 174, 112, 34, "Create");
    createBtn.color(kPrimaryBlue);
    createBtn.labelcolor(FL_WHITE);
    createBtn.labelfont(FL_HELVETICA_BOLD);

    Fl_Button cancelBtn(264, 174, 112, 34, "Cancel");

    createBtn.callback([](Fl_Widget* w, void* ptr) {
        auto* st = static_cast<DialogState*>(ptr);
        st->submitted = true;
        st->closed = true;
        w->window()->hide();
    }, &state);

    cancelBtn.callback([](Fl_Widget* w, void* ptr) {
        auto* st = static_cast<DialogState*>(ptr);
        st->submitted = false;
        st->closed = true;
        w->window()->hide();
    }, &state);

    dialog.end();
    dialog.show();

    while (dialog.shown() && !state.closed) {
        Fl::wait();
    }

    if (!state.submitted) {
        return;
    }

    std::string holderName = nameInput.value() ? nameInput.value() : "";
    AccountType type = (typeChoice.value() == 1) ? AccountType::Savings : AccountType::Checking;
    std::string depText = depositInput.value() ? depositInput.value() : "0";

    long long initialCents = 0;
    if (!parseCurrencyInput(depText, initialCents)) {
        setStatus("Error: Invalid initial deposit amount.", true);
        return;
    }

    std::string createdAccNum;
    OperationResult res = manager_.createAccount(holderName, type, initialCents, &createdAccNum);
    if (!res.ok) {
        setStatus("Error: " + res.message, true);
        return;
    }

    persist();
    searchInput_->value("");
    refreshAll(createdAccNum);
    setStatus(res.message, false);
}

void MainWindow::handleCloseAccount() {
    std::string accNum = selectedAccountNumber();
    if (accNum.empty()) {
        return;
    }
    const Account* acc = manager_.findAccount(accNum);
    if (!acc) {
        return;
    }

    int choice = fl_choice("Close account %s (%s)?\nNote: Account balance must be $0.00.",
                           "Cancel", "Close Account", nullptr,
                           acc->accountNumber.c_str(), acc->holderName.c_str());
    if (choice != 1) {
        return;
    }

    OperationResult res = manager_.closeAccount(accNum);
    if (!res.ok) {
        setStatus("Error: " + res.message, true);
        return;
    }

    persist();
    refreshAll();
    setStatus(res.message, false);
}

void MainWindow::handleDeposit() {
    std::string accNum = selectedAccountNumber();
    if (accNum.empty()) {
        setStatus("Error: Please select an account first.", true);
        return;
    }

    long long amountCents = 0;
    std::string amtText = dwAmountInput_->value() ? dwAmountInput_->value() : "";
    if (!parseCurrencyInput(amtText, amountCents) || amountCents <= 0) {
        setStatus("Error: Enter a valid positive deposit amount (e.g., 150.00).", true);
        return;
    }

    std::string note = dwNoteInput_->value() ? dwNoteInput_->value() : "";
    OperationResult res = manager_.deposit(accNum, amountCents, note);
    if (!res.ok) {
        setStatus("Error: " + res.message, true);
        return;
    }

    dwAmountInput_->value("");
    dwNoteInput_->value("");
    persist();
    refreshAll(accNum);
    setStatus(res.message, false);
}

void MainWindow::handleWithdraw() {
    std::string accNum = selectedAccountNumber();
    if (accNum.empty()) {
        setStatus("Error: Please select an account first.", true);
        return;
    }

    long long amountCents = 0;
    std::string amtText = dwAmountInput_->value() ? dwAmountInput_->value() : "";
    if (!parseCurrencyInput(amtText, amountCents) || amountCents <= 0) {
        setStatus("Error: Enter a valid positive withdrawal amount (e.g., 50.00).", true);
        return;
    }

    std::string note = dwNoteInput_->value() ? dwNoteInput_->value() : "";
    OperationResult res = manager_.withdraw(accNum, amountCents, note);
    if (!res.ok) {
        setStatus("Error: " + res.message, true);
        return;
    }

    dwAmountInput_->value("");
    dwNoteInput_->value("");
    persist();
    refreshAll(accNum);
    setStatus(res.message, false);
}

void MainWindow::handleTransfer() {
    std::string fromAcc = selectedAccountNumber();
    if (fromAcc.empty()) {
        setStatus("Error: Please select a source account first.", true);
        return;
    }

    int targetIdx = transferTargetChoice_->value();
    if (targetIdx < 0 || targetIdx >= static_cast<int>(transferTargetNumbers_.size())) {
        setStatus("Error: Please select a valid destination account.", true);
        return;
    }
    std::string toAcc = transferTargetNumbers_[static_cast<size_t>(targetIdx)];

    long long amountCents = 0;
    std::string amtText = transferAmountInput_->value() ? transferAmountInput_->value() : "";
    if (!parseCurrencyInput(amtText, amountCents) || amountCents <= 0) {
        setStatus("Error: Enter a valid positive transfer amount.", true);
        return;
    }

    std::string note = transferNoteInput_->value() ? transferNoteInput_->value() : "";
    OperationResult res = manager_.transfer(fromAcc, toAcc, amountCents, note);
    if (!res.ok) {
        setStatus("Error: " + res.message, true);
        return;
    }

    transferAmountInput_->value("");
    transferNoteInput_->value("");
    persist();
    refreshAll(fromAcc);
    setStatus(res.message, false);
}

} // namespace bank
