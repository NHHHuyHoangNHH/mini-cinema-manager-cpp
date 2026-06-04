#pragma once

#include "Types.h"

#include <string>

class Customer {
private:
    std::string id_;
    std::string fullName_;
    int age_;
    std::string phone_;
    MemberLevel memberLevel_;

public:
    Customer() = default;
    Customer(std::string id, std::string fullName, int age,
             std::string phone, MemberLevel memberLevel);

    const std::string& getId() const;
    const std::string& getFullName() const;
    int getAge() const;
    const std::string& getPhone() const;
    MemberLevel getMemberLevel() const;
};
