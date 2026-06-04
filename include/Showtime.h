#pragma once

#include <set>
#include <string>

class Showtime {
private:
    std::string id_;
    std::string movieId_;
    std::string roomId_;
    std::string date_;
    std::string startTime_;
    double basePrice_;
    std::set<std::string> bookedSeats_;

public:
    Showtime() = default;
    Showtime(std::string id, std::string movieId, std::string roomId,
             std::string date, std::string startTime, double basePrice);

    const std::string& getId() const;
    const std::string& getMovieId() const;
    const std::string& getRoomId() const;
    const std::string& getDate() const;
    const std::string& getStartTime() const;
    double getBasePrice() const;
    const std::set<std::string>& getBookedSeats() const;

    bool isSeatBooked(const std::string& seatCode) const;
    void bookSeat(const std::string& seatCode);
    int startMinutes() const;
};
