#pragma once

#include <string>

class Ticket {
private:
    std::string id_;
    std::string customerId_;
    std::string showtimeId_;
    std::string seatCode_;
    std::string ticketType_;
    std::string discountCode_;
    double finalPrice_;

public:
    Ticket() = default;
    Ticket(std::string id, std::string customerId, std::string showtimeId,
           std::string seatCode, std::string ticketType, std::string discountCode,
           double finalPrice);

    const std::string& getId() const;
    const std::string& getCustomerId() const;
    const std::string& getShowtimeId() const;
    const std::string& getSeatCode() const;
    const std::string& getTicketType() const;
    const std::string& getDiscountCode() const;
    double getFinalPrice() const;
};
