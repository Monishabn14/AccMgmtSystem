# Account Management System (C++ / FLTK)

A desktop banking application built with **C++17** and **FLTK**, providing clear banking logic, exact integer-cent arithmetic, persistent storage, and a clean user-friendly interface.

## Project Walkthrough
https://github.com/user-attachments/assets/df141fc4-dbb3-4db8-b8c9-52392c040714

---
## Features

- **Account Management**: Create Checking or Savings accounts with optional opening deposits, search/filter accounts live by number, name, or type, and safely close zero-balance accounts.
- **Deposit & Withdrawal**: Input validation, quick-amount presets (`$50`, `$100`, `$500`), optional transaction notes, and overdraft protection.
- **Fund Transfers**: Atomic transfers between accounts with instant balance updates and paired `Transfer Out` / `Transfer In` ledger entries.
- **Transaction History**: Per-account ledger showing timestamp, type, signed amount, resulting balance, and note (newest first).
- **Persistence**: Automatically saves and loads account and transaction data to `data/bank_data.db`. Seeds sample accounts on first run.

## Project Structure

- `include/Account.h`, `src/Account.cpp`: Domain types (`Account`, `Transaction`, `OperationResult`), currency formatting/parsing, and timestamp utilities.
- `include/BankManager.h`, `src/BankManager.cpp`: Core banking logic, validation, and file persistence.
- `include/MainWindow.h`, `src/MainWindow.cpp`, `src/main.cpp`: FLTK desktop GUI.
- `tests/test_bank.cpp`: Unit tests for currency parsing, account lifecycle, transactions, and persistence.

## Building & Running (MSYS2 UCRT64)

```powershell
# Compile and run unit tests
C:\msys64\ucrt64\bin\g++.exe -std=c++17 -Wall -Wextra -O2 -Iinclude src/Account.cpp src/BankManager.cpp tests/test_bank.cpp -o build/test_bank.exe
.\build\test_bank.exe

# Compile GUI application
C:\msys64\ucrt64\bin\g++.exe -std=c++17 -Wall -Wextra -O2 -Iinclude -Ithird_party\fltk\ucrt64\include src/Account.cpp src/BankManager.cpp src/MainWindow.cpp src/main.cpp -o build/AccMgmtSystem.exe -Lthird_party\fltk\ucrt64\lib -Wl,-Bstatic -lfltk -Wl,-Bdynamic -lole32 -luuid -lcomctl32 -lws2_32 -lgdi32 -lcomdlg32 -lgdiplus -lwinspool -mwindows

# Launch application
.\build\AccMgmtSystem.exe
```
