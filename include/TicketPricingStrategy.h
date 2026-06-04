#pragma once

#include <memory>
#include <string>

class TicketPricingStrategy {
public:
    virtual double calculatePrice(double basePrice) const = 0;
    virtual std::string getName() const = 0;
    virtual ~TicketPricingStrategy() = default;
};

class AdultPricing : public TicketPricingStrategy {
public:
    double calculatePrice(double basePrice) const override;
    std::string getName() const override;
};

class ChildPricing : public TicketPricingStrategy {
public:
    double calculatePrice(double basePrice) const override;
    std::string getName() const override;
};

class StudentPricing : public TicketPricingStrategy {
public:
    double calculatePrice(double basePrice) const override;
    std::string getName() const override;
};

std::unique_ptr<TicketPricingStrategy> createPricingStrategy(const std::string& type);
