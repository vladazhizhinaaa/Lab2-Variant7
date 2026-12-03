#include "TrainList.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <limits>
#include <filesystem>

#define NOMINMAX
#include <windows.h>

void showMenu() {
    std::cout << "\n========== ПОЕЗДА ==========\n";
    std::cout << "1. Добавить поезд\n";
    std::cout << "2. Вывести все поезда\n";
    std::cout << "3. Редактировать поезд\n";
    std::cout << "4. Удалить поезд\n";
    std::cout << "5. Поиск поездов по времени\n";
    std::cout << "6. Подсчет коротких слов в файле\n";
    std::cout << "0. Выход\n";
    std::cout << "============================\n";
    std::cout << "Выберите действие: ";
}

int readNumber() {
    std::string line;
    int number;
    char extra;

    if (!std::getline(std::cin, line))
        throw std::runtime_error("Ошибка ввода");

    std::istringstream stream(line);

    if (!(stream >> number) || (stream >> extra))
        throw std::invalid_argument(
            "Введите только целое число");

    return number;
}

// Проверка корректности времени
bool isValidSearchTime(const std::string& time) {
    if (time.size() != 5 || time[2] != ':')
        return false;

    for (int i = 0; i < 5; i++) {
        if (i == 2)
            continue;

        if (time[i] < '0' || time[i] > '9')
            return false;
    }

    int hours = std::stoi(time.substr(0, 2));
    int minutes = std::stoi(time.substr(3, 2));

    return hours >= 0 && hours <= 23 &&
        minutes >= 0 && minutes <= 59;
}

int selectTrain(const TrainList& trains) {
    if (trains.getSize() == 0)
        throw std::runtime_error("Список поездов пуст");

    trains.print();

    std::cout << "Введите номер поезда в списке: ";
    int number = readNumber();

    if (number < 1 || number > trains.getSize())
        throw std::out_of_range(
            "Поезд с таким номером не существует");

    return number - 1;
}

bool isLetter(wchar_t ch) {
    return
        (ch >= L'a' && ch <= L'z') ||
        (ch >= L'A' && ch <= L'Z') ||
        (ch >= L'а' && ch <= L'я') ||
        (ch >= L'А' && ch <= L'Я') ||
        ch == L'ё' || ch == L'Ё';
}

void countShortWords() {
    std::string filename;

    std::cout << "Введите путь к текстовому файлу: ";
    std::getline(std::cin, filename);

    if (filename.size() >= 2 &&
        filename.front() == '"' &&
        filename.back() == '"') {
        filename = filename.substr(
            1, filename.size() - 2);
    }

    if (filename.empty())
        throw std::invalid_argument(
            "Путь к файлу не указан");

    std::filesystem::path path =
        std::filesystem::u8path(filename);

    if (!std::filesystem::exists(path))
        throw std::runtime_error("Файл не найден");

    if (!std::filesystem::is_regular_file(path))
        throw std::runtime_error(
            "Указанный путь не является файлом");

    std::ifstream file(path, std::ios::binary);

    if (!file.is_open())
        throw std::runtime_error(
            "Не удалось открыть файл");

    std::ostringstream buffer;
    buffer << file.rdbuf();

    if (file.bad() || buffer.bad())
        throw std::runtime_error(
            "Ошибка чтения файла");

    std::string content = buffer.str();

    if (content.empty()) {
        std::cout << "Файл пуст.\n";
        std::cout << "Количество слов: 0\n";
        return;
    }

    if (content.size() >
        static_cast<size_t>(
            std::numeric_limits<int>::max()))
        throw std::runtime_error(
            "Файл слишком большой");

    int length = MultiByteToWideChar(
        CP_UTF8, MB_ERR_INVALID_CHARS,
        content.data(),
        static_cast<int>(content.size()),
        nullptr, 0);

    if (length <= 0)
        throw std::runtime_error(
            "Сохраните файл в кодировке UTF-8");

    std::wstring text(length, L'\0');

    if (!MultiByteToWideChar(
        CP_UTF8, MB_ERR_INVALID_CHARS,
        content.data(),
        static_cast<int>(content.size()),
        &text[0], length))
        throw std::runtime_error(
            "Ошибка преобразования текста");

    for (wchar_t& ch : text) {
        if (!isLetter(ch))
            ch = L' ';
    }

    std::wistringstream stream(text);

    std::wstring word;
    int count = 0;

    while (stream >> word) {
        if (word.length() <= 4)
            count++;
    }

    std::cout << "\nФайл успешно открыт.\n";
    std::cout << "Количество слов не более 4 букв: "
        << count << "\n";
}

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
                std::cout << "Введите позицию для добавления"
                    << " (от 1 до "
                    << trains.getSize() + 1
                    << "): ";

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
                std::getline(std::cin, time);

                if (!isValidSearchTime(time))
                    throw std::invalid_argument(
                        "Некорректное время. "
                        "Используйте формат ЧЧ:ММ");

                trains.search(time);
                break;
            }

            case 6:
                countShortWords();
                break;

            case 0:
                std::cout << "Завершение работы.\n";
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

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(),
                    '\n');
            }

            std::cout << "Попробуйте еще раз.\n";
        }
    }
}