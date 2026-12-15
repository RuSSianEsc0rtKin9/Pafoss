#pragma once
#include <string>
#include <vector>

struct Book {
    std::string title;
    std::string author;
    std::string genre;
    bool hasIllustrations;
    int pages;
};

std::vector<Book> loadBooks();
void saveBooks(const std::vector<Book>& books);
void addBook();
void removeBook();
void listBooks();
void listBooksByGenre(const std::string& genre);
