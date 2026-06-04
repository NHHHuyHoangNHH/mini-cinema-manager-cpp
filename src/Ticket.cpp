#include "Ticket.h"

Ticket::Ticket(std::string id, std::string customerId, std::string showtimeId,
               std::string seatCode, std::string ticketType, std::string discountCode,
               double finalPrice)
    : id_(std::move(id)),
      customerId_(std::move(customerId)),
      showtimeId_(std::move(showtimeId)),
      seatCode_(std::move(seatCode)),
      ticketType_(std::move(ticketType)),
      discountCode_(std::move(discountCode)),
      finalPrice_(finalPrice) {}

const std::string& Ticket::getId() const { return id_; }
const std::string& Ticket::getCustomerId() const { return customerId_; }
const std::string& Ticket::getShowtimeId() const { return showtimeId_; }
const std::string& Ticket::getSeatCode() const { return seatCode_; }
const std::string& Ticket::getTicketType() const { return ticketType_; }
const std::string& Ticket::getDiscountCode() const { return discountCode_; }
double Ticket::getFinalPrice() const { return finalPrice_; }
