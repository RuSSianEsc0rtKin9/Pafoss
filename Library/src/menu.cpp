#include "menu.h"
#include "book.h"
#include "reader.h"
#include "history.h"
#include "department.h"
#include <iostream>
#include <vector>
#include <string>
#include <conio.h>   // _getch()

// Управление: стрелки вверх/вниз, Enter — выбор, Esc — выход (-1).
int showMenu(const std::string& title, const std::vector<std::string>& items) {
    int selected = 0;
    while (true) {
        system("cls"); // очистка экрана (Windows)
        std::cout << "=== " << title << " ===\n\n";
        for (int i = 0; i < (int)items.size(); ++i) {
            if (i == selected) std::cout << " > " << items[i] << "\n";
            else               std::cout << "   " << items[i] << "\n";
        }
        int key = _getch();
        if (key == 224) {            // спец-клавиша (стрелки)
            key = _getch();
            if (key == 72) {         // вверх
                if (selected > 0) --selected;
                else selected = (int)items.size() - 1;
            }
            else if (key == 80) {  // вниз
                if (selected < (int)items.size() - 1) ++selected;
                else selected = 0;
            }
        }
        else if (key == 13) {      // Enter
            return selected;
        }
        else if (key == 27) {      // Esc
            return -1;
        }
    }
}

void runMainMenu() {
    std::vector<std::string> items = {
        "Книги", "Читатели", "Выдача/Возврат", "История", "Отделы", "Выход"
    };
    while (true) {
        int choice = showMenu("БИБЛИОТЕКА", items);
        if (choice == -1 || choice == 5) break;
        switch (choice) {
        case 0: /* меню книг */ break;
        case 1: /* меню читателей */ break;
        case 2: /* выдача/возврат */ break;
        case 3: /* история */ break;
        case 4: /* отделы */ break;
        }
    }
}
