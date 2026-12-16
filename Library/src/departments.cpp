#include "department.h"
#include <iostream>
#include <fstream>

using namespace std;

// Загрузка отделов из файла
vector<string> loadDepartments()
{
    vector<string> departments;
    ifstream file("departments.txt");

    string name;

    while (getline(file, name))
    {
        if (!name.empty())
        {
            departments.push_back(name);
        }
    }

    file.close();

    return departments;
}

// Сохранение отделов в файл
void saveDepartments(const vector<string>& departments)
{
    ofstream file("departments.txt");

    for (int i = 0; i < departments.size(); i++)
    {
        file << departments[i] << endl;
    }

    file.close();
}

// Добавление отдела
void addDepartment()
{
    vector<string> departments = loadDepartments();

    string name;

    cout << "Введите название отдела: ";
    getline(cin >> ws, name);

    // Проверка, есть ли такой отдел
    for (int i = 0; i < departments.size(); i++)
    {
        if (departments[i] == name)
        {
            cout << "Такой отдел уже существует!" << endl;
            return;
        }
    }

    departments.push_back(name);

    saveDepartments(departments);

    cout << "Отдел успешно добавлен!" << endl;
}

// Удаление отдела по номеру
void removeDepartment()
{
    vector<string> departments = loadDepartments();

    if (departments.empty())
    {
        cout << "Список отделов пуст!" << endl;
        return;
    }

    listDepartments();

    int number;

    cout << "Введите номер отдела для удаления: ";
    cin >> number;

    if (number < 1 || number > departments.size())
    {
        cout << "Такого номера нет!" << endl;
        return;
    }

    departments.erase(departments.begin() + number - 1);

    saveDepartments(departments);

    cout << "Отдел удален!" << endl;
}

// Вывод списка отделов
void listDepartments()
{
    vector<string> departments = loadDepartments();

    if (departments.empty())
    {
        cout << "Список отделов пуст!" << endl;
        return;
    }

    cout << "\n===== ОТДЕЛЫ БИБЛИОТЕКИ =====" << endl;

    for (int i = 0; i < departments.size(); i++)
    {
        cout << i + 1 << ". " << departments[i] << endl;
    }
}
