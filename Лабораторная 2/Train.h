#ifndef TRAIN_H
#define TRAIN_H

#include <iostream>
#include <string>

class TRAIN {
private:
    std::string destination_;
    int number_;
    std::string departureTime_;

public:
    TRAIN();

    TRAIN(std::string destination,
        int number, std::string departureTime);

    TRAIN(const TRAIN& other);
    ~TRAIN();

    std::string getDestination() const;
    int getNumber() const;
    std::string getDepartureTime() const;

    void setDestination(std::string value);
    void setNumber(int value);
    void setDepartureTime(std::string value);

    static bool isValidTime(const std::string& value);

    TRAIN& operator=(const TRAIN& other);

    bool operator<(const TRAIN& other) const;

    friend std::istream& operator>>(
        std::istream& in, TRAIN& train);

    friend std::ostream& operator<<(
        std::ostream& out, const TRAIN& train);
};

#endif
