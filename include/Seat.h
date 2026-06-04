#pragma once

#include <string>

class Seat {
private:
    char row_;
    int number_;

public:
    Seat() = default;
    Seat(char row, int number);

    char getRow() const;
    int getNumber() const;
    std::string code() const;
};
