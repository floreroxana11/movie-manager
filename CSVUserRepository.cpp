#include "CSVUserRepository.h"
#include <fstream>
#include <Windows.h>

CSVUserRepository::CSVUserRepository(const std::string& filename) : UserRepository{ filename } {}

void CSVUserRepository::saveToFile() const {
    std::ofstream file(filename);
    for (const auto& movie : watchlist)
        file << movie;
}

void CSVUserRepository::openInApp() const {
    ShellExecuteA(NULL, "open", filename.c_str(), NULL, NULL, SW_SHOWMAXIMIZED);
}
