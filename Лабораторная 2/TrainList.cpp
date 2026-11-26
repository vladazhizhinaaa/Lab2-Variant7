#include "TrainList.h"
#include <stdexcept>
#include <utility>
#include <limits>

#define NOMINMAX
#include <windows.h>

// Конструктор без параметров
TrainList::TrainList()
    : trains_(new TRAIN[1]),
    size_(0), capacity_(1) {

    std::cout << "TrainList: конструктор без параметров\n";
}

// Конструктор с параметрами
TrainList::TrainList(int capacity)
    : trains_(nullptr), size_(0),
    capacity_(capacity) {

    if (capacity <= 0)
        throw std::invalid_argument(
            "Размер массива должен быть больше нуля");

    trains_ = new TRAIN[capacity_];

    std::cout << "TrainList: конструктор с параметрами\n";
}

// Конструктор копирования
TrainList::TrainList(const TrainList& other)
    : trains_(new TRAIN[other.capacity_]),
    size_(other.size_),
    capacity_(other.capacity_) {

    try {
        for (int i = 0; i < size_; i++)
            trains_[i] = other.trains_[i];
    }
    catch (...) {
        delete[] trains_;
        throw;
    }

    std::cout << "TrainList: конструктор копирования\n";
}

// Деструктор
TrainList::~TrainList() {
    delete[] trains_;

    std::cout << "TrainList: деструктор\n";
}

// Увеличение размера массива
void TrainList::resize() {
    if (capacity_ >
        std::numeric_limits<int>::max() / 2)
        throw std::overflow_error(
            "Размер массива слишком большой");

    int newCapacity = capacity_ * 2;

    TRAIN* newTrains = new TRAIN[newCapacity];

    try {
        for (int i = 0; i < size_; i++)
            newTrains[i] = trains_[i];
    }
    catch (...) {
        delete[] newTrains;
        throw;
    }

    delete[] trains_;

    trains_ = newTrains;
    capacity_ = newCapacity;
}

// Получение количества поездов
int TrainList::getSize() const {
    return size_;
}

// Получение вместимости массива
int TrainList::getCapacity() const {
    return capacity_;
}

// Получение отдельного объекта
const TRAIN& TrainList::getTrain(int index) const {
    if (index < 0 || index >= size_)
        throw std::out_of_range(
            "Поезд с таким номером записи не существует");

    return trains_[index];
}

// Изменение объекта
void TrainList::setTrain(int index,
    const TRAIN& train) {

    getTrain(index);

    trains_[index] = train;

    sort();
}

// Добавление поезда на выбранную позицию
void TrainList::add(int position) {
    if (position < 0 || position > size_)
        throw std::out_of_range(
            "Некорректная позиция для добавления");

    TRAIN train;
    std::cin >> train;

    if (size_ == capacity_)
        resize();

    for (int i = size_; i > position; i--)
        trains_[i] = trains_[i - 1];

    trains_[position] = train;
    size_++;

    sort();

    std::cout << "\nПоезд успешно добавлен!\n";
    std::cout << "Записи отсортированы по пунктам назначения.\n";
}

// Удаление поезда
void TrainList::remove(int index) {
    getTrain(index);

    for (int i = index; i < size_ - 1; i++)
        trains_[i] = trains_[i + 1];

    size_--;

    trains_[size_] = TRAIN();

    std::cout << "\nПоезд успешно удален!\n";
}

// Редактирование записи
void TrainList::edit(int index) {
    getTrain(index);

    std::cout << "\nТекущие данные поезда:\n";
    std::cout << trains_[index];

    std::cout << "\nВведите новые данные:\n";

    TRAIN train;
    std::cin >> train;

    setTrain(index, train);

    std::cout << "\nЗапись успешно изменена!\n";
}

// Вывод всех поездов
void TrainList::print() const {
    if (size_ == 0) {
        std::cout << "\nСписок поездов пуст.\n";
        return;
    }

    std::cout << "\n===== СПИСОК ПОЕЗДОВ =====\n";

    for (int i = 0; i < size_; i++) {
        std::cout << "\nЗапись № " << i + 1 << "\n";
        std::cout << trains_[i];
        std::cout << "-------------------------\n";
    }

    std::cout << "\nВсего поездов: " << size_ << "\n";
}

// Алфавитная сортировка
void TrainList::sort() {
    for (int i = 0; i < size_ - 1; i++) {
        for (int j = 0; j < size_ - i - 1; j++) {

            int result = CompareStringEx(
                L"ru-RU",
                NORM_IGNORECASE,
                nullptr , 0,
                nullptr, 0,
                nullptr, nullptr, 0);

            std::string first =
                trains_[j].getDestination();

            std::string second =
                trains_[j + 1].getDestination();

            int firstSize = MultiByteToWideChar(
                CP_UTF8, 0, first.c_str(),
                -1, nullptr, 0);

            int secondSize = MultiByteToWideChar(
                CP_UTF8, 0, second.c_str(),
                -1, nullptr, 0);

            if (firstSize == 0 || secondSize == 0)
                throw std::runtime_error(
                    "Ошибка преобразования текста");

            std::wstring firstWide(firstSize, L'\0');
            std::wstring secondWide(secondSize, L'\0');

            MultiByteToWideChar(
                CP_UTF8, 0, first.c_str(), -1,
                &firstWide[0], firstSize);

            MultiByteToWideChar(
                CP_UTF8, 0, second.c_str(), -1,
                &secondWide[0], secondSize);

            result = CompareStringEx(
                L"ru-RU",
                NORM_IGNORECASE,
                firstWide.c_str(), -1,
                secondWide.c_str(), -1,
                nullptr, nullptr, 0);

            if (result == 0)
                throw std::runtime_error(
                    "Ошибка сравнения названий");

            if (result == CSTR_GREATER_THAN) {
                TRAIN temp(trains_[j]);
                trains_[j] = trains_[j + 1];
                trains_[j + 1] = temp;
            }
        }
    }
}

// Поиск поездов по времени отправления
void TrainList::search(
    const std::string& time) const {

    if (!TRAIN::isValidTime(time))
        throw std::invalid_argument(
            "Некорректное время. Используйте формат ЧЧ:ММ");

    bool found = false;

    std::cout << "\nПоезда, отправляющиеся после "
        << time << ":\n";

    for (int i = 0; i < size_; i++) {
        if (trains_[i].getDepartureTime() > time) {

            std::cout << "\n" << trains_[i];
            std::cout << "-------------------------\n";

            found = true;
        }
    }

    if (!found)
        std::cout << "Подходящих поездов нет.\n";
}

// Перегрузка оператора присваивания
TrainList& TrainList::operator=(
    const TrainList& other) {

    if (this != &other) {
        TrainList temp(other);

        std::swap(trains_, temp.trains_);
        std::swap(size_, temp.size_);
        std::swap(capacity_, temp.capacity_);
    }

    return *this;
}

// Перегрузка оператора индексирования
const TRAIN& TrainList::operator[](int index) const {
    return getTrain(index);
}
