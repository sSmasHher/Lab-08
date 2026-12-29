/***************************
 * Автор: Полудинцев Никита *
 * Вариант: 23              *
 * Лабораторная номер 8     *
 ***************************/

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    string fileName;

    // Вводим название файла.
    cout << "Enter file name: ";
    getline(cin, fileName);

    // Открываем файл для чтения.
    ifstream file(fileName);

    // Проверяем, удалось ли открыть файл.
    if (!file.is_open()) {
        cout << "File not found" << endl;
        return 1;
    }

    cout << "File opened" << endl;

    file.close();

    return 0;
}