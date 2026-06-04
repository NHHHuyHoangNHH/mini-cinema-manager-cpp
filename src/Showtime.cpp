#include "Showtime.h"

#include <cctype>
#include <stdexcept>

namespace {
bool isDateFormat(const std::string& date) {
    return date.size() == 10 && date[4] == '-' && date[7] == '-' &&
           std::isdigit(static_cast<unsigned char>(date[0])) &&
           std::isdigit(static_cast<unsigned char>(date[1])) &&
           std::isdigit(static_cast<unsigned char>(date[2])) &&
           std::isdigit(static_cast<unsigned char>(date[3])) &&
           std::isdigit(static_cast<unsigned char>(date[5])) &&
           std::isdigit(static_cast<unsigned char>(date[6])) &&
           std::isdigit(static_cast<unsigned char>(date[8])) &&
           std::isdigit(static_cast<unsigned char>(date[9]));
}

bool isTimeFormat(const std::string& time) {
    return time.size() == 5 && time[2] == ':' &&
           std::isdigit(static_cast<unsigned char>(time[0])) &&
           std::isdigit(static_cast<unsigned char>(time[1])) &&
           std::isdigit(static_cast<unsigned char>(time[3])) &&
           std::isdigit(static_cast<unsigned char>(time[4]));
}
}

Showtime::Showtime(std::string id, std::string movieId, std::string roomId,
                   std::string date, std::string startTime, double basePrice)
    : id_(std::move(id)),
      movieId_(std::move(movieId)),
      roomId_(std::move(roomId)),
      date_(std::move(date)),
      startTime_(std::move(startTime)),
      basePrice_(basePrice) {
    if (basePrice_ < 0) {
        throw std::invalid_argument("Base price cannot be negative.");
    }
    if (!isDateFormat(date_)) {
        throw std::invalid_argument("Invalid date format. Expected YYYY-MM-DD.");
    }
    if (!isTimeFormat(startTime_)) {
        throw std::invalid_argument("Invalid time format. Expected HH:MM.");
    }
    startMinutes();
}

const std::string& Showtime::getId() const { return id_; }
const std::string& Showtime::getMovieId() const { return movieId_; }
const std::string& Showtime::getRoomId() const { return roomId_; }
const std::string& Showtime::getDate() const { return date_; }
const std::string& Showtime::getStartTime() const { return startTime_; }
double Showtime::getBasePrice() const { return basePrice_; }
const std::set<std::string>& Showtime::getBookedSeats() const { return bookedSeats_; }

bool Showtime::isSeatBooked(const std::string& seatCode) const {
    return bookedSeats_.count(seatCode) > 0;
}

void Showtime::bookSeat(const std::string& seatCode) {
    if (!bookedSeats_.insert(seatCode).second) {
        throw std::runtime_error("Seat " + seatCode + " is already booked.");
    }
}

int Showtime::startMinutes() const {
    if (startTime_.size() != 5 || startTime_[2] != ':') {
        throw std::runtime_error("Invalid time format. Expected HH:MM.");
    }
    int hour = std::stoi(startTime_.substr(0, 2));
    int minute = std::stoi(startTime_.substr(3, 2));
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        throw std::runtime_error("Invalid time value.");
    }
    return hour * 60 + minute;
}
