#pragma once
#include <string>
#include <vector>

struct Reader {
    std::string fullName;
    std::string phone;
};

std::vector<Reader> loadReaders();
void saveReaders(const std::vector<Reader>& readers);
void addReader();
void removeReader();
void listReaders();
