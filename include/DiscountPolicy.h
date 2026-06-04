#pragma once

#include "Customer.h"

#include <memory>
#include <string>

class DiscountPolicy {
public:
    virtual double applyDiscount(double currentPrice, const Customer& customer) const = 0;
    virtual std::string getCode() const = 0;
    virtual ~DiscountPolicy() = default;
};

class PercentageDiscount : public DiscountPolicy {
private:
    std::string code_;
    double percent_;

public:
    PercentageDiscount(std::string code, double percent);
    double applyDiscount(double currentPrice, const Customer& customer) const override;
    std::string getCode() const override;
};

class FixedAmountDiscount : public DiscountPolicy {
private:
    std::string code_;
    double amount_;

public:
    FixedAmountDiscount(std::string code, double amount);
    double applyDiscount(double currentPrice, const Customer& customer) const override;
    std::string getCode() const override;
};

class MembershipDiscount : public DiscountPolicy {
private:
    std::string code_;
    MemberLevel requiredLevel_;
    double percent_;

public:
    MembershipDiscount(std::string code, MemberLevel requiredLevel, double percent);
    double applyDiscount(double currentPrice, const Customer& customer) const override;
    std::string getCode() const override;
};
