#pragma once

#include "Types.h"

#include <string>

class Movie {
private:
    std::string id_;
    std::string title_;
    std::string genre_;
    int durationMinutes_;
    int ageRestriction_;
    MovieStatus status_;

public:
    Movie() = default;
    Movie(std::string id, std::string title, std::string genre,
          int durationMinutes, int ageRestriction, MovieStatus status);

    const std::string& getId() const;
    const std::string& getTitle() const;
    const std::string& getGenre() const;
    int getDurationMinutes() const;
    int getAgeRestriction() const;
    MovieStatus getStatus() const;

    void updateInfo(const std::string& title, const std::string& genre,
                    int durationMinutes, int ageRestriction);
    void stopShowing();
    bool isShowing() const;
};
