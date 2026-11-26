#include "TrainList.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>

#define NOMINMAX
#include <windows.h>

// Вывод главного меню
void showMenu() {
    std::cout << "\n========== ПОЕЗДА ==========\n";
    std::cout << "1. Добавить поезд\n";
    std::cout << "2. Вывести все поезда\n";
    std::cout << "3. Изменить запись\n";
    std::cout << "4. Удалить поезд\n";
    std::cout << "5. Найти поезда по времени отправления\n";
    std::cout << "6. Подсчитать короткие слова в файле\n";
    std::cout << "0. Выход\n";
    std::cout << "============================\n";
    std::cout << "Выберите действие: ";
}

// Ввод целого числа
int readNumber() {
    std::string line;

    if (!std::getline(std::cin, line))
        throw std::runtime_error("Ошибка ввода");

    std::istringstream stream(line);

    int number;
    char extra;

    if (!(stream >> number) || (stream >> extra))
        throw std::invalid_argument(
            "Необходимо ввести целое число");

    return number;
}

// Выбор записи
int selectTrain(const TrainList& trains) {
    if (trains.getSize() == 0)
        throw std::runtime_error(
            "Список поездов пуст");

    trains.print();

    std::cout << "Введите номер записи: ";

    int index = readNumber();

    if (index < 1 || index > trains.getSize())
        throw std::out_of_range(
            "Запись с таким номером не существует");

    return index - 1;
}

// Проверка, является ли символ буквой
bool isLetter(wchar_t symbol) {
    return (symbol >= L'A' && symbol <= L'Z') ||
        (symbol >= L'a' && symbol <= L'z') ||
        (symbol >= L'А' && symbol <= L'Я') ||
        (symbol >= L'а' && symbol <= L'я') ||
        symbol == L'Ё' || symbol == L'ё';
}

// Преобразование текста UTF-8
std::wstring toWide(const std::string& text) {
    if (text.empty())
        return L"";

    int length = MultiByteToWideChar(
        CP_UTF8, MB_ERR_INVALID_CHARS,
        text.c_str(),
        static_cast<int>(text.size()),
        nullptr, 0);

    if (length == 0)
        throw std::runtime_error(
            "Ошибка кодировки. Сохраните файл в UTF-8");

    std::wstring result(length, L'\0');

    if (!MultiByteToWideChar(
        CP_UTF8, MB_ERR_INVALID_CHARS,
        text.c_str(),
        static_cast<int>(text.size()),
        &result[0], length))
        throw std::runtime_error(
            "Ошибка преобразования текста");

    return result;
}

// Подсчет коротких слов в файле
void countShortWords() {
    std::string filename;

    std::cout << "Введите имя текстового файла: ";

    if (!std::getline(std::cin, filename) ||
        filename.empty())
        throw std::invalid_argument(
            "Не указано имя файла");

    // Файловый поток
    std::ifstream file(filename);

    if (!file)
        throw std::runtime_error(
            "Не удалось открыть файл");

    // Строковый поток
    std::ostringstream buffer;
    buffer << file.rdbuf();

    if (file.bad())
        throw std::runtime_error(
            "Ошибка чтения файла");

    std::string text = buffer.str();

    std::wstring wideText = toWide(text);

    // Замена знаков препинания и цифр пробелами
    for (wchar_t& symbol : wideText) {
        if (!isLetter(symbol))
            symbol = L' ';
    }

    // Разделение текста на отдельные слова
    std::wistringstream stream(wideText);

    std::wstring word;
    int count = 0;

    while (stream >> word) {
        if (word.length() <= 4)
            count++;
    }

    std::cout << "\nИсходный текст:\n";
    std::cout << text << "\n";

    std::cout << "\nКоличество слов, состоящих "
        << "не более чем из четырех букв: "
        << count << "\n";
}

// Главная функция
int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    TrainList trains;

    while (true) {
        try {
            showMenu();

            int choice = readNumber();

            switch (choice) {
            case 1: {
                std::cout << "Введите позицию для добавления (1-"
                    << trains.getSize() + 1 << "): " ;
                int position = readNumber();

                if (position < 1 ||
                    position > trains.getSize() + 1)
                    throw std::out_of_range(
                        "Некорректная позиция");

                trains.add(position - 1);
                break;
            }

            case 2:
                trains.print();
                break;

            case 3:
                trains.edit(selectTrain(trains));
                break;

            case 4:
                trains.remove(selectTrain(trains));
                break;

            case 5: {
                std::string time;

                std::cout << "Введите время (ЧЧ:ММ): ";

                if (!std::getline(std::cin, time))
                    throw std::runtime_error(
                        "Ошибка ввода времени");

                trains.search(time);
                break;
            }

            case 6:
                countShortWords();
                break;

            case 0:
                std::cout << "\nЗавершение работы программы.\n";
                return 0;

            default:
                throw std::invalid_argument(
                    "Такого пункта меню не существует");
            }
        }
        catch (const std::exception& error) {
            std::cout << "\nОшибка: "
                << error.what() << "\n";

            if (std::cin.eof())
                return 0;

            std::cin.clear();
        }
    }
};