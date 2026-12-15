#pragma once
#include <string>
#include <vector>

struct HistoryRecord {
    std::string readerName;
    std::string bookTitle;
    std::string issueDate;
    int days;
    std::string returnDate; // пусто = не возвращена
};

std::vector<HistoryRecord> loadHistory();
void saveHistory(const std::vector<HistoryRecord>& records);
void lendBook();
void returnBook();
void listHistory();
void listReaderBooks(const std::string& readerName);
