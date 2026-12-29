/***************************
 * Автор: Полудинцев Никита *
 * Вариант: 23              *
 * Лабораторная номер 8     *
 ***************************/

#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

using namespace std;

void readPrices(string fileName, int& sum, int& count) {
    string line;
    int price;
    size_t position;

    const int minPrice = 1;
    const int maxPrice = 10000;
    const int maxCount = 100;

    // Открываем файл.
    ifstream file(fileName);

    // Если файл не открылся, создаём исключение.
    if (!file.is_open()) {
        throw runtime_error("File not found");
    }

    // Читаем файл построчно.
    while (getline(file, line)) {
        count++;

        try {
            // Преобразуем строку в целое число.
            price = stoi(line, &position);

            // Проверяем, вся ли строка была числом.
            if (position != line.size()) {
                throw runtime_error("Invalid number");
            }

            // Проверяем допустимую цену.
            if (price < minPrice || price > maxPrice) {
                throw runtime_error("Invalid price");
            }

            // Проверяем количество цен.
            if (count > maxCount) {
                throw runtime_error("Too many prices");
            }

            // Прибавляем цену к общей сумме.
            sum = sum + price;

        }
        catch (const exception& error) {
            // Сообщаем номер строки, в которой произошла ошибка.
            throw runtime_error("Line " + to_string(count)
                + ": " + error.what());
        }
    }

    // Проверяем, не произошла ли ошибка чтения.
    if (file.bad() || !file.eof()) {
        throw runtime_error("Reading error");
    }

    // Проверяем, не оказался ли файл пустым.
    if (count == 0) {
        throw runtime_error("Empty file");
    }

    file.close();
}

int main() {
    string fileName;
    int sum = 0;
    int count = 0;
    double average;

    cout << "Enter file name: ";
    getline(cin, fileName);

    try {
        // Читаем цены из файла.
        readPrices(fileName, sum, count);

        // Вычисляем среднюю цену.
        average = sum * 1.0 / count;

        cout << "Sum: " << sum << endl;
        cout << "Average: " << average << endl;

    }
    catch (const exception& error) {
        // Выводим сообщение об ошибке.
        cout << error.what() << endl;
        return 1;
    }

    return 0;
}