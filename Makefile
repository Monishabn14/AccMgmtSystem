CXX := C:/msys64/ucrt64/bin/g++.exe
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -Iinclude -Ithird_party/fltk/ucrt64/include
LDFLAGS := -Lthird_party/fltk/ucrt64/lib -Wl,-Bstatic -lfltk -Wl,-Bdynamic -lole32 -luuid -lcomctl32 -lws2_32 -lgdi32 -lcomdlg32 -lgdiplus -lwinspool -mwindows

APP_SRCS := src/Account.cpp src/BankManager.cpp src/MainWindow.cpp src/main.cpp
TEST_SRCS := src/Account.cpp src/BankManager.cpp tests/test_bank.cpp

.PHONY: all app test clean

all: app test

app: build/AccMgmtSystem.exe

build/AccMgmtSystem.exe: $(APP_SRCS)
	@if not exist build mkdir build
	$(CXX) $(CXXFLAGS) $(APP_SRCS) -o $@ $(LDFLAGS)

test: build/test_bank.exe
	.\build\test_bank.exe

build/test_bank.exe: $(TEST_SRCS)
	@if not exist build mkdir build
	$(CXX) -std=c++17 -Wall -Wextra -O2 -Iinclude $(TEST_SRCS) -o $@

clean:
	@if exist build rmdir /s /q build
