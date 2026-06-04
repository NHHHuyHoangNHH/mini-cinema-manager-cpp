#include "TicketPricingStrategy.h"

#include <stdexcept>

double AdultPricing::calculatePrice(double basePrice) const {
    return basePrice;
}

std::string AdultPricing::getName() const {
    return "Adult";
}

double ChildPricing::calculatePrice(double basePrice) const {
    return basePrice * 0.7;
}

std::string ChildPricing::getName() const {
    return "Child";
}

double StudentPricing::calculatePrice(double basePrice) const {
    return basePrice * 0.8;
}

std::string StudentPricing::getName() const {
    return "Student";
}

std::unique_ptr<TicketPricingStrategy> createPricingStrategy(const std::string& type) {
    if (type == "Adult") {
        return std::make_unique<AdultPricing>();
    }
    if (type == "Child") {
        return std::make_unique<ChildPricing>();
    }
    if (type == "Student") {
        return std::make_unique<StudentPricing>();
    }
    throw std::runtime_error("Unknown ticket type: " + type);
}
