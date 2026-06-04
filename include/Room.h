#pragma once

#include "Seat.h"
#include "Types.h"

#include <string>
#include <vector>

class Room {
private:
    std::string id_;
    std::string name_;
    int rows_;
    int seatsPerRow_;
    RoomType type_;

public:
    Room() = default;
    Room(std::string id, std::string name, int rows, int seatsPerRow, RoomType type);

    const std::string& getId() const;
    const std::string& getName() const;
    int getRows() const;
    int getSeatsPerRow() const;
    RoomType getType() const;

    void updateInfo(const std::string& name, int rows, int seatsPerRow, RoomType type);
    bool hasSeat(const std::string& seatCode) const;
    int capacity() const;
    double surcharge() const;
    std::vector<Seat> seats() const;
};
