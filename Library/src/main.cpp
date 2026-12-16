#include <windows.h>
#include "menu.h"

int main() {
    // Включаем UTF-8 в консоли Windows, чтобы русский текст отображался корректно
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    runMainMenu();
    return 0;
}
