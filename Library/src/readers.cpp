#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>

using namespace std;

struct Reader {
    string name;
    string phone;
    string books;
};

Reader readers[100];
int readerCount = 0;

// сохранить всех в файл
void save() {
    ofstream file("readers.txt");
    file << readerCount << endl;
    for (int i = 0; i < readerCount; i++) {
        file << readers[i].name << endl;
        file << readers[i].phone << endl;
        file << readers[i].books << endl;
    }
}

// загрузить из файла
void load() {
    ifstream file("readers.txt");
    if (!file) return;
    file >> readerCount;
    file.ignore();
    for (int i = 0; i < readerCount; i++) {
        getline(file, readers[i].name);
        getline(file, readers[i].phone);
        getline(file, readers[i].books);
    }
}

// спросить строку у пользователя
string ask(string text) {
    string answer;
    cout << text;
    getline(cin, answer);
    return answer;
}

// найти номер читателя, -1 если нет
int find(string name) {
    for (int i = 0; i < readerCount; i++) {
        if (readers[i].name == name) return i;
    }
    return -1;
}

// показать одного читателя
void show(int i) {
    cout << "\nФИО: " << readers[i].name << endl;
    cout << "Телефон: " << readers[i].phone << endl;
    cout << "Книги: " << readers[i].books << endl;
}

int main() {
    // русский язык в консоли
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    load();
    string choice;

    while (true) {
        cout << "\n1. Добавить читателя\n2. Удалить читателя\n";
        cout << "3. Список читателей\n4. Выдать книгу\n";
        cout << "5. Найти читателя\n6. Найти книгу\n";
        cout << "7. Все книги\n8. Удалить всех\n0. Выход\n";
        choice = ask("Выбор: ");

        if (choice == "1") {
            if (readerCount == 100) {
                cout << "Нет места\n";
                continue;
            }
            readers[readerCount].name = ask("ФИО: ");
            readers[readerCount].phone = ask("Телефон: ");
            readers[readerCount].books = "";
            readerCount++;
            save();
        }
        else if (choice == "2") {
            int n = find(ask("ФИО: "));
            if (n == -1) {
                cout << "Не найден\n";
                continue;
            }
            // сдвигаем всех на одно место назад
            for (int i = n; i < readerCount - 1; i++) {
                readers[i] = readers[i + 1];
            }
            readerCount--;
            save();
        }
        else if (choice == "3") {
            for (int i = 0; i < readerCount; i++) show(i);
        }
        else if (choice == "4") {
            int n = find(ask("ФИО: "));
            if (n == -1) {
                cout << "Не найден\n";
                continue;
            }
            readers[n].books += ask("Книга: ") + "; ";
            save();
        }
        else if (choice == "5") {
            int n = find(ask("ФИО: "));
            if (n == -1) cout << "Не найден\n";
            else show(n);
        }
        else if (choice == "6") {
            string book = ask("Книга: ");
            for (int i = 0; i < readerCount; i++) {
                if (readers[i].books.find(book) != string::npos) show(i);
            }
        }
        else if (choice == "7") {
            for (int i = 0; i < readerCount; i++) {
                if (readers[i].books != "") {
                    cout << readers[i].books << " - " << readers[i].name << endl;
                }
            }
        }
        else if (choice == "8") {
            readerCount = 0;   // читателей больше нет
            save();            // в файле тоже пусто
            cout << "Все удалены\n";
        }
        else if (choice == "0") {
            break;
        }
    }
}
