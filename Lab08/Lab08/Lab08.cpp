/*************************************
* Автор:   Полудинцев Никита         *
* Задание: Исключения                *
* Вариант: 23                        *
*************************************/

#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <cstddef>

using namespace std;

void readPrices(string fileName, int& priceSum, int& priceCount) {
  const int minPrice = 1;
  const int maxPrice = 10000;
  const int maxCount = 100;
  string priceLine;
  string errorPrefix;
  int price;
  size_t parsedLength;
  ifstream file;

  file.open(fileName);

  if (!file.is_open()) {
    throw runtime_error("File not found");
  }

  while (getline(file, priceLine)) {
    ++priceCount;
    errorPrefix = "Line " + to_string(priceCount) + ": ";

    if (priceCount > maxCount) {
      throw runtime_error(errorPrefix + "Too many prices");
    }

    try {
      price = stoi(priceLine, &parsedLength);
    } catch (const invalid_argument&) {
      throw runtime_error(errorPrefix + "Invalid number");
    } catch (const out_of_range&) {
      throw runtime_error(errorPrefix + "Invalid price");
    }

    // stoi can read a numeric prefix without consuming the entire string.
    if (parsedLength != priceLine.size()) {
      throw runtime_error(errorPrefix + "Invalid number");
    }

    if (price < minPrice || price > maxPrice) {
      throw runtime_error(errorPrefix + "Invalid price");
    }

    priceSum = priceSum + price;
  }

  // getline also stops if reading fails before the end of the file.
  if (file.bad() || !file.eof()) {
    throw runtime_error("Reading error");
  }

  if (priceCount == 0) {
    throw runtime_error("Empty file");
  }

  file.close();
}

int main() {
  string fileName;
  int priceSum = 0;
  int priceCount = 0;
  double average;

  cout << "Enter file name: ";
  getline(cin, fileName);

  try {
    readPrices(fileName, priceSum, priceCount);
    average = priceSum * 1.0 / priceCount;

    cout << "Sum: " << priceSum
      << "\nAverage: " << average;
  } catch (const exception& error) {
    cout << error.what();
    return 1;
  }

  return 0;
}
