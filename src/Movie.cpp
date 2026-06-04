#include "Movie.h"

#include <stdexcept>

std::string toString(MovieStatus status) {
    return status == MovieStatus::Showing ? "Showing" : "Stopped";
}

std::string toString(RoomType type) {
    if (type == RoomType::VIP) {
        return "VIP";
    }
    if (type == RoomType::IMAX) {
        return "IMAX";
    }
    return "Standard";
}

std::string toString(MemberLevel level) {
    if (level == MemberLevel::Silver) {
        return "Silver";
    }
    if (level == MemberLevel::Gold) {
        return "Gold";
    }
    return "Regular";
}

MovieStatus movieStatusFromString(const std::string& text) {
    return text == "Stopped" ? MovieStatus::Stopped : MovieStatus::Showing;
}

RoomType roomTypeFromString(const std::string& text) {
    if (text == "VIP") {
        return RoomType::VIP;
    }
    if (text == "IMAX") {
        return RoomType::IMAX;
    }
    return RoomType::Standard;
}

MemberLevel memberLevelFromString(const std::string& text) {
    if (text == "Silver") {
        return MemberLevel::Silver;
    }
    if (text == "Gold") {
        return MemberLevel::Gold;
    }
    return MemberLevel::Regular;
}

Movie::Movie(std::string id, std::string title, std::string genre,
             int durationMinutes, int ageRestriction, MovieStatus status)
    : id_(std::move(id)),
      title_(std::move(title)),
      genre_(std::move(genre)),
      durationMinutes_(durationMinutes),
      ageRestriction_(ageRestriction),
      status_(status) {
    if (durationMinutes_ <= 0) {
        throw std::invalid_argument("Movie duration must be positive.");
    }
    if (ageRestriction_ < 0) {
        throw std::invalid_argument("Age restriction cannot be negative.");
    }
}

const std::string& Movie::getId() const { return id_; }
const std::string& Movie::getTitle() const { return title_; }
const std::string& Movie::getGenre() const { return genre_; }
int Movie::getDurationMinutes() const { return durationMinutes_; }
int Movie::getAgeRestriction() const { return ageRestriction_; }
MovieStatus Movie::getStatus() const { return status_; }

void Movie::updateInfo(const std::string& title, const std::string& genre,
                       int durationMinutes, int ageRestriction) {
    if (durationMinutes <= 0) {
        throw std::invalid_argument("Movie duration must be positive.");
    }
    if (ageRestriction < 0) {
        throw std::invalid_argument("Age restriction cannot be negative.");
    }
    title_ = title;
    genre_ = genre;
    durationMinutes_ = durationMinutes;
    ageRestriction_ = ageRestriction;
}

void Movie::stopShowing() {
    status_ = MovieStatus::Stopped;
}

bool Movie::isShowing() const {
    return status_ == MovieStatus::Showing;
}
