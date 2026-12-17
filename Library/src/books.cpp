#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>

using namespace std;

const string BOOKS_FILE = "books.txt";
const int MAX_BOOKS = 100;

struct Book {
	int id;
	string title;
	string author;
	string category;
	bool hasIllustrations;
	int pages;
	bool available;
};

bool isValidBook(const Book& book, string& errorMessage) {
	if (book.title.empty() || book.author.empty() || book.category.empty() ||
		book.title.find(';') != string::npos || book.author.find(';') != string::npos ||
		book.category.find(';') != string::npos) {
		errorMessage = "Поля не могут быть пустыми или содержать ';'.";
		return false;
	}
	if (book.pages <= 0) {
		errorMessage = "Страниц должно быть больше нуля.";
		return false;
	}
	return true;
}

int loadBooks(Book books[]) {
	ifstream input(BOOKS_FILE);
	string line;
	int count = 0;

	while (getline(input, line) && count < MAX_BOOKS) {
		if (line.empty()) continue;

		string parts[7];
		int p = 0;
		size_t start = 0, pos = 0;
		while ((pos = line.find(';', start)) != string::npos && p < 6) {
			parts[p++] = line.substr(start, pos - start);
			start = pos + 1;
		}
		parts[p] = line.substr(start);

		if (p == 6) {
			books[count] = { stoi(parts[0]), parts[1], parts[2], parts[3],
			parts[4] == "1", stoi(parts[5]), parts[6] == "1" };
			count++;
		}
	}
	return count;
}

bool saveBooks(Book books[], int count) {
	ofstream output(BOOKS_FILE);
	if (!output.is_open()) return false;

	for (int i = 0; i < count; i++) {
		output << books[i].id << ';' << books[i].title << ';' << books[i].author << ';'
			<< books[i].category << ';' << books[i].hasIllustrations << ';'
			<< books[i].pages << ';' << books[i].available << '\n';
	}
	return true;
}

int findBookIndexById(Book books[], int count, int id) {
	for (int i = 0; i < count; i++) {
		if (books[i].id == id) return i;
	}
	return -1;
}

void bubbleSortBooksByTitle(Book books[], int count) {
	for (int i = 0; i < count - 1; i++) {
		for (int j = 0; j < count - i - 1; j++) {
			if (books[j].title > books[j + 1].title) {
				Book temp = books[j];
				books[j] = books[j + 1];
				books[j + 1] = temp;
			}
		}
	}
}

bool addBook(Book book, string& errorMessage) {
	if (!isValidBook(book, errorMessage)) return false;

	Book books[MAX_BOOKS];
	int count = loadBooks(books);
	if (count >= MAX_BOOKS) { errorMessage = "База заполнена."; return false; }

	int maxId = 0;
	for (int i = 0; i < count; i++) {
		if (books[i].id > maxId) maxId = books[i].id;
	}

	book.id = maxId + 1;
	book.available = true;
	books[count++] = book;
	return saveBooks(books, count);
}

bool editBook(int id, const Book& newData, string& errorMessage) {
	if (!isValidBook(newData, errorMessage)) return false;

	Book books[MAX_BOOKS];
	int count = loadBooks(books);
	int index = findBookIndexById(books, count, id);
	if (index == -1) { errorMessage = "Книга не найдена."; return false; }

	books[index].title = newData.title;
	books[index].author = newData.author;
	books[index].category = newData.category;
	books[index].hasIllustrations = newData.hasIllustrations;
	books[index].pages = newData.pages;
	return saveBooks(books, count);
}

bool deleteBook(int id, string& errorMessage) {
	Book books[MAX_BOOKS];
	int count = loadBooks(books);
	int index = findBookIndexById(books, count, id);
	if (index == -1) { errorMessage = "Книга не найдена."; return false; }
	if (!books[index].available) { errorMessage = "Книга выдана читателю."; return false; }

	for (int i = index; i < count - 1; i++) {
		books[i] = books[i + 1];
	}
	return saveBooks(books, count - 1);
}

int getCategories(Book books[], int count, string categories[]) {
	int catCount = 0;
	for (int i = 0; i < count; i++) {
		bool exists = false;
		for (int j = 0; j < catCount; j++) {
			if (categories[j] == books[i].category) exists = true;
		}
		if (!exists) categories[catCount++] = books[i].category;
	}

	for (int i = 0; i < catCount - 1; i++) {
		for (int j = 0; j < catCount - i - 1; j++) {
			if (categories[j] > categories[j + 1]) {
				string temp = categories[j];
				categories[j] = categories[j + 1];
				categories[j + 1] = temp;
			}
		}
	}
	return catCount;
}

int getBooksByCategory(Book books[], int count, const string& category, Book result[]) {
	int resCount = 0;
	for (int i = 0; i < count; i++) {
		if (books[i].category == category) result[resCount++] = books[i];
	}
	bubbleSortBooksByTitle(result, resCount);
	return resCount;
}

void printBook(const Book& book) {
	cout << "ID: " << book.id << "\nНазвание: " << book.title
		<< "\nАвтор: " << book.author << "\nКатегория: " << book.category
		<< "\nИллюстрации: " << (book.hasIllustrations ? "да" : "нет")
		<< "\nСтраниц: " << book.pages
		<< "\nСтатус: " << (book.available ? "в библиотеке" : "выдана") << '\n';
}

void printBooks(Book books[], int count) {
	if (count == 0) { cout << "В этой категории книг нет.\n"; return; }
	for (int i = 0; i < count; i++) {
		printBook(books[i]);
		cout << "--------------------------\n";
	}
}

bool setBookAvailability(int id, bool available, string& errorMessage) {
	Book books[MAX_BOOKS];
	int count = loadBooks(books);
	int index = findBookIndexById(books, count, id);
	if (index == -1) { errorMessage = "Книга не найдена."; return false; }

	books[index].available = available;
	return saveBooks(books, count);
}
