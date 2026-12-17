#include "history.h"
#include "storage.h"
#include "book.h"
#include "reader.h"
#include <iostream>

using namespace std;

string FILE_NAME = "data/history.txt";

bool exists(string name, bool isBook) {
    if (isBook) {
        for (Book b : loadBooks()) if (b.title == name) return true;
    }
    else {
        for (Reader r : loadReaders()) if (r.fullName == name) return true;
    }
    return false;
}

vector<HistoryRecord> loadHistory() {
    vector<HistoryRecord> res;
    if (!fileExists(FILE_NAME)) return res;
    for (string line : readAllLines(FILE_NAME)) {
        vector<string> p = splitLine(line, '|');
        if (p.size() >= 5) res.push_back({ p[0], p[1], p[2], stoi(p[3]), p[4] });
    }
    return res;
}

void saveHistory(const vector<HistoryRecord>& records) {
    vector<string> lines;
    for (HistoryRecord r : records)
        lines.push_back(joinLine({ r.readerName, r.bookTitle, r.issueDate, to_string(r.days), r.returnDate }, '|'));
    writeAllLines(FILE_NAME, lines);
}

void lendBook() {
    string reader, book, date;
    int days;
    cout << "Читатель: "; getline(cin >> ws, reader);
    cout << "Книга: ";    getline(cin, book);
    if (!exists(reader, false) || !exists(book, true)) { cout << "Не найдено.\n"; return; }

    vector<HistoryRecord> rec = loadHistory();
    for (HistoryRecord r : rec)
        if (r.bookTitle == book && r.returnDate == "") { cout << "Уже выдана.\n"; return; }

    cout << "Дата: "; getline(cin, date);
    cout << "Срок: "; cin >> days; cin.ignore();

    rec.push_back({ reader, book, date, days, "" });
    saveHistory(rec);
    cout << "Выдано.\n";
}

void returnBook() {
    string reader, book, date;
    cout << "Читатель: "; getline(cin >> ws, reader);
    cout << "Книга: ";    getline(cin, book);

    vector<HistoryRecord> rec = loadHistory();
    for (HistoryRecord& r : rec) {
        if (r.readerName == reader && r.bookTitle == book && r.returnDate == "") {
            cout << "Дата возврата: "; getline(cin, date);
            r.returnDate = date;
            saveHistory(rec);
            cout << "Возвращено.\n";
            return;
        }
    }
    cout << "Не найдено.\n";
}

void listHistory() {
    for (HistoryRecord r : loadHistory())
        cout << r.readerName << " | " << r.bookTitle << " | " << r.issueDate << " | " << (r.returnDate == "" ? "На руках" : r.returnDate) << "\n";
}

void listReaderBooks(const string& readerName) {
    for (HistoryRecord r : loadHistory())
        if (r.readerName == readerName && r.returnDate == "") cout << "- " << r.bookTitle << "\n";
}
