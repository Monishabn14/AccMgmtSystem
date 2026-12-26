#include "BankManager.h"
#include "MainWindow.h"

#include <FL/Fl.H>
#include <filesystem>
#include <string>
#include <sys/stat.h>

// Compatibility shim when linking prebuilt FLTK 1.4.5 against older MinGW-w64 CRT
#ifdef stat64
#undef stat64
#endif
extern "C" int stat64(const char* path, struct _stat64* buf) {
    return _stat64(path, buf);
}

int main(int argc, char** argv) {
    const std::string dataPath = "data/bank_data.db";

    bank::BankManager manager;
    if (std::filesystem::exists(dataPath)) {
        manager.loadFromFile(dataPath);
    } else {
        manager.seedSampleData();
        manager.saveToFile(dataPath);
    }

    bank::MainWindow mainWindow(manager, dataPath);
    mainWindow.show(argc, argv);

    return Fl::run();
}
