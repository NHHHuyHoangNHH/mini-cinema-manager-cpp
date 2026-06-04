#pragma once

#include <string>

enum class MovieStatus {
    Showing,
    Stopped
};

enum class RoomType {
    Standard,
    VIP,
    IMAX
};

enum class MemberLevel {
    Regular,
    Silver,
    Gold
};

std::string toString(MovieStatus status);
std::string toString(RoomType type);
std::string toString(MemberLevel level);

MovieStatus movieStatusFromString(const std::string& text);
RoomType roomTypeFromString(const std::string& text);
MemberLevel memberLevelFromString(const std::string& text);
