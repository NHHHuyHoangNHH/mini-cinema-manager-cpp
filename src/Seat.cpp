#include "Seat.h"

#include <stdexcept>

Seat::Seat(char row, int number) : row_(row), number_(number) {
    if (row_ < 'A' || row_ > 'Z' || number_ <= 0) {
        throw std::invalid_argument("Invalid seat.");
    }
}

char Seat::getRow() const { return row_; }
int Seat::getNumber() const { return number_; }

std::string Seat::code() const {
    return std::string(1, row_) + std::to_string(number_);
}
