// bookks.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#include "Books.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

const string BOOKS_FILE = "books.txt"; // имя файла базы книг

bool isValidText(const string& text) { // проверка текста
    return !text.empty() && text.find(';') == string::npos; // строка не пустая и без ';'
}

bool isValidBook(const Book& book, string& errorMessage) { // проверка полей книги
    if (!isValidText(book.title) || !isValidText(book.author) || !isValidText(book.category)) {
        errorMessage = "Текстовые поля не могут быть пустыми или содержать ';'.";
        return false;
    }
    if (book.pages <= 0) { // страниц должно быть больше 0
        errorMessage = "Количество страниц должно быть больше нуля.";
        return false;
    }
    return true;
}

vector<string> splitLine(const string& line) { // делим строку из файла по символу ';' на 7 полей
    vector<string> fields; // вектор для частей строки
    string field; // переменная для одной части
    stringstream stream(line); // превращаем строку в поток для чтения через getline
    while (getline(stream, field, ';')) { // читаем строку до ';' и добавляем часть в вектор
        fields.push_back(field);
    }
    return fields;
}

vector<Book> loadBooks() { // загрузка книг из файла books.txt
    vector<Book> books;
    ifstream input(BOOKS_FILE); // открываем файл для чтения
    if (!input.is_open()) return books; // если файл не открылся, возвращаем пустой вектор

    string line;
    while (getline(input, line)) { // читаем файл построчно
        if (line.empty()) continue; // пропускаем пустые строки
        vector<string> fields = splitLine(line); // разбиваем строку на 7 частей
        if (fields.size() != 7) continue; // пропускаем строку, если полей не 7

        try {
            Book book;
            book.id = stoi(fields[0]); // переводим ID из строки в число
            book.title = fields[1]; // название
            book.author = fields[2]; // автор
            book.category = fields[3]; // категория
            book.hasIllustrations = (fields[4] == "1"); // "1" -> true, иначе false
            book.pages = stoi(fields[5]); // переводим страницы из строки в число
            book.available = (fields[6] == "1"); // "1" - true (в библиотеке), "0" - false (выдана)

            if (book.id > 0 && book.pages > 0 && // проверка чисел и флагов перед добавлением
                (fields[4] == "0" || fields[4] == "1") &&
                (fields[6] == "0" || fields[6] == "1")) {
                books.push_back(book); // добавляем книгу в вектор
            }
        }
        catch (...) { // пропускаем строку при ошибке перевода текста в число
            continue;
        }
    }
    return books;
}

bool saveBooks(const vector<Book>& books) { // сохранение списка книг в файл
    ofstream output(BOOKS_FILE, ios::trunc); // открываем файл для записи, ios::trunc очищает старое содержимое
    if (!output.is_open()) return false;

    for (size_t i = 0; i < books.size(); ++i) { // записываем каждую книгу строкой через ';'
        output << books[i].id << ';'
            << books[i].title << ';'
            << books[i].author << ';'
            << books[i].category << ';'
            << (books[i].hasIllustrations ? 1 : 0) << ';' // переводим bool в 1 или 0
            << books[i].pages << ';'
            << (books[i].available ? 1 : 0) << '\n';
    }
    return output.good(); // проверяем, что запись прошла без ошибок
}

bool addBook(Book book, string& errorMessage) { // добавление книги
    errorMessage.clear(); // очищаем текст ошибки
    if (!isValidBook(book, errorMessage)) return false; // проверяем поля книги

    vector<Book> books = loadBooks(); // загружаем книги из файла
    int maxId = 0;
    for (size_t i = 0; i < books.size(); ++i) { // ищем максимальный ID
        if (books[i].id > maxId) maxId = books[i].id;
    }

    book.id = maxId + 1; // задаём ID на 1 больше максимального
    book.available = true; // книга доступна
    books.push_back(book); // добавляем книгу в вектор

    if (!saveBooks(books)) { // сохраняем вектор в файл
        errorMessage = "Не удалось сохранить файл.";
        return false;
    }
    return true;
}

bool editBook(int id, const Book& newData, string& errorMessage) { // редактирование книги по ID
    errorMessage.clear();
    if (!isValidBook(newData, errorMessage)) return false; // проверяем данные

    vector<Book> books = loadBooks();
    int index = findBookIndexById(books, id); // ищем индекс книги по ID
    if (index == -1) { // если индекс -1, книга не найдена
        errorMessage = "Книга не найдена.";
        return false;
    }

    // обновляем поля книги (ID и статус не меняем)
    books[index].title = newData.title;
    books[index].author = newData.author;
    books[index].category = newData.category;
    books[index].hasIllustrations = newData.hasIllustrations;
    books[index].pages = newData.pages;

    if (!saveBooks(books)) { // сохраняем изменения в файл
        errorMessage = "Не удалось сохранить изменения.";
        return false;
    }
    return true;
}

bool deleteBook(int id, string& errorMessage) { // удаление книги по ID
    errorMessage.clear();
    vector<Book> books = loadBooks();
    int index = findBookIndexById(books, id); // ищем индекс книги по ID
    if (index == -1) {
        errorMessage = "Книга не найдена.";
        return false;
    }
    if (!books[index].available) { // запрещаем удаление, если книга выдана
        errorMessage = "Нельзя удалить книгу, которая выдана читателю.";
        return false;
    }

    books.erase(books.begin() + index); // удаляем элемент из вектора по индексу
    if (!saveBooks(books)) { // сохраняем вектор в файл
        errorMessage = "Не удалось сохранить файл.";
        return false;
    }
    return true;
}

vector<string> getCategories(const vector<Book>& books) { // получение списка категорий без повторов
    vector<string> categories;
    for (size_t i = 0; i < books.size(); ++i) {
        bool exists = false; // флаг наличия категории в списке
        for (size_t j = 0; j < categories.size(); ++j) {
            if (categories[j] == books[i].category) {
                exists = true; // категория уже есть
                break;
            }
        }
        if (!exists) categories.push_back(books[i].category); // добавляем категорию, если её нет
    }

    // сортировка категорий по алфавиту методом пузырька
    for (size_t i = 0; i + 1 < categories.size(); ++i) {
        for (size_t j = 0; j + 1 < categories.size() - i; ++j) {
            if (categories[j] > categories[j + 1]) {
                string temp = categories[j]; // меняем элементы местами
                categories[j] = categories[j + 1];
                categories[j + 1] = temp;
            }
        }
    }
    return categories;
}

vector<Book> getBooksByCategory(const vector<Book>& books, const string& category) { // отбор книг по категории
    vector<Book> result;
    for (size_t i = 0; i < books.size(); ++i) {
        if (books[i].category == category) result.push_back(books[i]); // добавляем книги нужной категории
    }
    bubbleSortBooksByTitle(result); // сортируем по названию
    return result;
}

int findBookIndexById(const vector<Book>& books, int id) { // поиск индекса книги по ID
    for (size_t i = 0; i < books.size(); ++i) {
        if (books[i].id == id) return static_cast<int>(i); // возвращаем индекс книги
    }
    return -1; // книга не найдена
}

void bubbleSortBooksByTitle(vector<Book>& books) { // сортировка книг по названию методом пузырька
    for (size_t i = 0; i + 1 < books.size(); ++i) {
        bool swapped = false; // флаг обмена элементов за проход
        for (size_t j = 0; j + 1 < books.size() - i; ++j) {
            if (books[j].title > books[j + 1].title) { // меняем книги местами, если нарушен алфавитный порядок
                Book temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break; // выходим, если обменов не было
    }
}

void printBook(const Book& book) { // вывод одной книги
    cout << "ID: " << book.id << '\n'
        << "Название: " << book.title << '\n'
        << "Автор: " << book.author << '\n'
        << "Категория: " << book.category << '\n'
        << "Иллюстрации: " << (book.hasIllustrations ? "да" : "нет") << '\n'
        << "Количество страниц: " << book.pages << '\n'
        << "Статус: " << (book.available ? "в библиотеке" : "выдана") << '\n';
}

void printBooks(const vector<Book>& books) { // вывод списка книг
    if (books.empty()) {
        cout << "В этой категории книг нет.\n";
        return;
    }
    for (size_t i = 0; i < books.size(); ++i) {
        printBook(books[i]);
        cout << "--------------------------\n";
    }
}

bool setBookAvailability(int id, bool available, string& errorMessage) { // изменение статуса доступности книги
    errorMessage.clear();
    vector<Book> books = loadBooks();
    int index = findBookIndexById(books, id); // ищем индекс книги по ID
    if (index == -1) {
        errorMessage = "Книга не найдена.";
        return false;
    }
    books[index].available = available; // записываем статус (true или false)
    if (!saveBooks(books)) { // сохраняем в файл
        errorMessage = "Не удалось обновить статус книги.";
        return false;
    }
    return true;
}



// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
