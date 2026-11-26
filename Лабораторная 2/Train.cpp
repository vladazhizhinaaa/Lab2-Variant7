#include "Train.h"
#include <stdexcept>
#include <sstream>
#include <cctype>

// Конструктор без параметров
TRAIN::TRAIN()
    : destination_(""), number_(0),
    departureTime_("00:00") {

    std::cout << "TRAIN: конструктор без параметров\n";
}

// Конструктор с параметрами
TRAIN::TRAIN(std::string destination,
    int number, std::string departureTime) {

    setDestination(destination);
    setNumber(number);
    setDepartureTime(departureTime);

    std::cout << "TRAIN: конструктор с параметрами\n";
}

// Конструктор копирования
TRAIN::TRAIN(const TRAIN& other)
    : destination_(other.destination_),
    number_(other.number_),
    departureTime_(other.departureTime_) {

    std::cout << "TRAIN: конструктор копирования\n";
}

// Деструктор
TRAIN::~TRAIN() {
    std::cout << "TRAIN: деструктор\n";
}

// Методы get
std::string TRAIN::getDestination() const {
    return destination_;
}

int TRAIN::getNumber() const {
    return number_;
}

std::string TRAIN::getDepartureTime() const {
    return departureTime_;
}

// Методы set
void TRAIN::setDestination(std::string value) {
    if (value.find_first_not_of(" \t\r\n")
        == std::string::npos)
        throw std::invalid_argument(
            "Пункт назначения не может быть пустым");

    destination_ = value;
}

void TRAIN::setNumber(int value) {
    if (value <= 0)
        throw std::invalid_argument(
            "Номер поезда должен быть больше нуля");

    number_ = value;
}

void TRAIN::setDepartureTime(std::string value) {
    if (!isValidTime(value))
        throw std::invalid_argument(
            "Некорректное время. Используйте формат ЧЧ:ММ");

    departureTime_ = value;
}

// Проверка правильности времени
bool TRAIN::isValidTime(const std::string& value) {
    if (value.size() != 5 || value[2] != ':')
        return false;

    for (int i = 0; i < 5; i++) {
        if (i != 2 && !std::isdigit(
            static_cast<unsigned char>(value[i])))
            return false;
    }

    int hours = std::stoi(value.substr(0, 2));
    int minutes = std::stoi(value.substr(3, 2));

    return hours >= 0 && hours <= 23 &&
        minutes >= 0 && minutes <= 59;
}

// Перегрузка оператора присваивания
TRAIN& TRAIN::operator=(const TRAIN& other) {
    if (this != &other) {
        destination_ = other.destination_;
        number_ = other.number_;
        departureTime_ = other.departureTime_;
    }

    return *this;
}

// Перегрузка оператора сравнения
bool TRAIN::operator<(const TRAIN& other) const {
    return destination_ < other.destination_;
}

// Перегрузка оператора ввода
std::istream& operator>>(std::istream& in,
    TRAIN& train) {

    std::string destination;
    std::string departureTime;
    std::string numberText;
    int number;
    char extra;

    if (&in == &std::cin)
        std::cout << "Введите пункт назначения: ";

    if (!std::getline(in, destination))
        throw std::runtime_error("Ошибка ввода данных");

    if (&in == &std::cin)
        std::cout << "Введите номер поезда: ";

    if (!std::getline(in, numberText))
        throw std::runtime_error("Ошибка ввода данных");

    std::istringstream numberStream(numberText);

    if (!(numberStream >> number) ||
        (numberStream >> extra))
        throw std::invalid_argument(
            "Номер поезда должен быть целым числом");

    if (&in == &std::cin)
        std::cout << "Введите время отправления (ЧЧ:ММ): ";

    if (!std::getline(in, departureTime))
        throw std::runtime_error("Ошибка ввода данных");

    TRAIN temp(destination, number, departureTime);

    train = temp;

    return in;
}

// Перегрузка оператора вывода
std::ostream& operator<<(std::ostream& out,
    const TRAIN& train) {

    out << "Пункт назначения: "
        << train.getDestination() << "\n";

    out << "Номер поезда: "
        << train.getNumber() << "\n";

    out << "Время отправления: "
        << train.getDepartureTime() << "\n";

    return out;
}