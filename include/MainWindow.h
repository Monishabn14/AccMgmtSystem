#pragma once

#include "BankManager.h"

#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Group.H>
#include <FL/Fl_Hold_Browser.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Tabs.H>

#include <string>
#include <vector>

namespace bank {

class MainWindow {
public:
    MainWindow(BankManager& manager, const std::string& dataFilePath);
    ~MainWindow();

    void show(int argc, char** argv);

private:
    void buildUi();
    void refreshAll(const std::string& selectAccountNumber = "");
    void refreshAccountList(const std::string& selectAccountNumber = "");
    void refreshSelectedAccountDetails();
    void refreshTransferTargets();
    void setStatus(const std::string& message, bool isError);
    void persist();

    std::string selectedAccountNumber() const;

    // Callbacks
    static void onSearchChanged(Fl_Widget* w, void* data);
    static void onAccountSelected(Fl_Widget* w, void* data);
    static void onNewAccountClicked(Fl_Widget* w, void* data);
    static void onCloseAccountClicked(Fl_Widget* w, void* data);
    static void onDepositClicked(Fl_Widget* w, void* data);
    static void onWithdrawClicked(Fl_Widget* w, void* data);
    static void onTransferClicked(Fl_Widget* w, void* data);
    static void onQuickAmountClicked(Fl_Widget* w, void* data);

    void handleNewAccount();
    void handleCloseAccount();
    void handleDeposit();
    void handleWithdraw();
    void handleTransfer();
    void handleQuickAmount(const char* amountText);

    BankManager& manager_;
    std::string dataFilePath_;

    std::vector<std::string> displayedAccountNumbers_;
    std::vector<std::string> transferTargetNumbers_;

    Fl_Double_Window* window_ = nullptr;

    // Header
    Fl_Group* headerGroup_ = nullptr;
    Fl_Box* titleBox_ = nullptr;
    Fl_Box* summaryBox_ = nullptr;

    // Left panel
    Fl_Group* leftPanel_ = nullptr;
    Fl_Input* searchInput_ = nullptr;
    Fl_Hold_Browser* accountBrowser_ = nullptr;
    Fl_Button* newAccountBtn_ = nullptr;
    Fl_Button* closeAccountBtn_ = nullptr;

    // Right panel
    Fl_Group* rightPanel_ = nullptr;
    Fl_Group* cardGroup_ = nullptr;
    Fl_Box* holderNameBox_ = nullptr;
    Fl_Box* accountMetaBox_ = nullptr;
    Fl_Box* balanceValueBox_ = nullptr;

    Fl_Tabs* actionTabs_ = nullptr;
    Fl_Group* depositWithdrawTab_ = nullptr;
    Fl_Input* dwAmountInput_ = nullptr;
    Fl_Input* dwNoteInput_ = nullptr;
    Fl_Button* quick50Btn_ = nullptr;
    Fl_Button* quick100Btn_ = nullptr;
    Fl_Button* quick500Btn_ = nullptr;
    Fl_Button* depositBtn_ = nullptr;
    Fl_Button* withdrawBtn_ = nullptr;

    Fl_Group* transferTab_ = nullptr;
    Fl_Choice* transferTargetChoice_ = nullptr;
    Fl_Input* transferAmountInput_ = nullptr;
    Fl_Input* transferNoteInput_ = nullptr;
    Fl_Button* transferBtn_ = nullptr;

    Fl_Box* historyTitleBox_ = nullptr;
    Fl_Box* historyHeaderBox_ = nullptr;
    Fl_Hold_Browser* historyBrowser_ = nullptr;

    // Status bar
    Fl_Box* statusBox_ = nullptr;
};

} // namespace bank
