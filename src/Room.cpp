#include "Room.h"

#include <cctype>
#include <stdexcept>

Room::Room(std::string id, std::string name, int rows, int seatsPerRow, RoomType type)
    : id_(std::move(id)),
      name_(std::move(name)),
      rows_(rows),
      seatsPerRow_(seatsPerRow),
      type_(type) {
    if (rows_ <= 0 || rows_ > 26 || seatsPerRow_ <= 0) {
        throw std::invalid_argument("Invalid room size.");
    }
}

const std::string& Room::getId() const { return id_; }
const std::string& Room::getName() const { return name_; }
int Room::getRows() const { return rows_; }
int Room::getSeatsPerRow() const { return seatsPerRow_; }
RoomType Room::getType() const { return type_; }

void Room::updateInfo(const std::string& name, int rows, int seatsPerRow, RoomType type) {
    if (rows <= 0 || rows > 26 || seatsPerRow <= 0) {
        throw std::invalid_argument("Invalid room size.");
    }
    name_ = name;
    rows_ = rows;
    seatsPerRow_ = seatsPerRow;
    type_ = type;
}

bool Room::hasSeat(const std::string& seatCode) const {
    if (seatCode.size() < 2 || !std::isalpha(static_cast<unsigned char>(seatCode[0]))) {
        return false;
    }
    char row = static_cast<char>(std::toupper(static_cast<unsigned char>(seatCode[0])));
    int number = 0;
    try {
        number = std::stoi(seatCode.substr(1));
    } catch (...) {
        return false;
    }
    return row >= 'A' && row < static_cast<char>('A' + rows_) && number >= 1 && number <= seatsPerRow_;
}

int Room::capacity() const {
    return rows_ * seatsPerRow_;
}

double Room::surcharge() const {
    if (type_ == RoomType::VIP) {
        return 20000.0;
    }
    if (type_ == RoomType::IMAX) {
        return 40000.0;
    }
    return 0.0;
}

std::vector<Seat> Room::seats() const {
    std::vector<Seat> result;
    for (int r = 0; r < rows_; ++r) {
        for (int n = 1; n <= seatsPerRow_; ++n) {
            result.emplace_back(static_cast<char>('A' + r), n);
        }
    }
    return result;
}
