#include "DiscountPolicy.h"

#include <algorithm>

PercentageDiscount::PercentageDiscount(std::string code, double percent)
    : code_(std::move(code)), percent_(percent) {}

double PercentageDiscount::applyDiscount(double currentPrice, const Customer&) const {
    return std::max(0.0, currentPrice * (1.0 - percent_ / 100.0));
}

std::string PercentageDiscount::getCode() const {
    return code_;
}

FixedAmountDiscount::FixedAmountDiscount(std::string code, double amount)
    : code_(std::move(code)), amount_(amount) {}

double FixedAmountDiscount::applyDiscount(double currentPrice, const Customer&) const {
    return std::max(0.0, currentPrice - amount_);
}

std::string FixedAmountDiscount::getCode() const {
    return code_;
}

MembershipDiscount::MembershipDiscount(std::string code, MemberLevel requiredLevel, double percent)
    : code_(std::move(code)), requiredLevel_(requiredLevel), percent_(percent) {}

double MembershipDiscount::applyDiscount(double currentPrice, const Customer& customer) const {
    if (customer.getMemberLevel() != requiredLevel_) {
        return currentPrice;
    }
    return std::max(0.0, currentPrice * (1.0 - percent_ / 100.0));
}

std::string MembershipDiscount::getCode() const {
    return code_;
}
