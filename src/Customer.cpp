#include "Customer.h"

#include <stdexcept>

Customer::Customer(std::string id, std::string fullName, int age,
                   std::string phone, MemberLevel memberLevel)
    : id_(std::move(id)),
      fullName_(std::move(fullName)),
      age_(age),
      phone_(std::move(phone)),
      memberLevel_(memberLevel) {
    if (age_ < 0) {
        throw std::invalid_argument("Customer age cannot be negative.");
    }
}

const std::string& Customer::getId() const { return id_; }
const std::string& Customer::getFullName() const { return fullName_; }
int Customer::getAge() const { return age_; }
const std::string& Customer::getPhone() const { return phone_; }
MemberLevel Customer::getMemberLevel() const { return memberLevel_; }
