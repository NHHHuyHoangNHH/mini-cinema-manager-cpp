#pragma once

#include "Customer.h"
#include "DiscountPolicy.h"
#include "Movie.h"
#include "Room.h"
#include "Showtime.h"
#include "Ticket.h"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

class CinemaSystem {
private:
    std::unordered_map<std::string, Movie> movies_;
    std::unordered_map<std::string, Room> rooms_;
    std::unordered_map<std::string, Customer> customers_;
    std::unordered_map<std::string, Showtime> showtimes_;
    std::unordered_map<std::string, std::shared_ptr<DiscountPolicy>> discounts_;
    std::vector<Ticket> tickets_;
    int nextTicketNumber_ = 1;

    const Movie& requireMovie(const std::string& movieId) const;
    const Room& requireRoom(const std::string& roomId) const;
    const Customer& requireCustomer(const std::string& customerId) const;
    Showtime& requireShowtime(const std::string& showtimeId);
    const Showtime& requireShowtime(const std::string& showtimeId) const;

public:
    void addMovie(const Movie& movie);
    void updateMovie(const std::string& id, const std::string& title,
                     const std::string& genre, int duration, int ageRestriction);
    void stopMovie(const std::string& id);
    std::vector<Movie> searchMoviesByName(const std::string& keyword) const;
    std::vector<Movie> filterMoviesByGenre(const std::string& genre) const;
    std::vector<Movie> showingMovies() const;

    void addRoom(const Room& room);
    void updateRoom(const std::string& id, const std::string& name,
                    int rows, int seatsPerRow, RoomType type);
    bool roomExists(const std::string& id) const;

    void addCustomer(const Customer& customer);
    const Customer* findCustomerByPhone(const std::string& phone) const;

    void addShowtime(const Showtime& showtime);
    std::vector<Showtime> showtimesByDate(const std::string& date) const;
    std::vector<Showtime> showtimesByMovie(const std::string& movieId) const;

    void addDiscount(std::shared_ptr<DiscountPolicy> discount);
    Ticket sellTicket(const std::string& showtimeId, const std::string& customerId,
                      const std::string& seatCode, const std::string& ticketType,
                      const std::string& discountCode = "");

    int totalTicketsSold() const;
    double totalRevenue() const;
    std::vector<std::pair<std::string, double>> revenueByMovie() const;
    std::vector<std::pair<std::string, double>> revenueByDate() const;
    std::vector<std::pair<std::string, double>> topMoviesByRevenue(int limit) const;
    double occupancyRate(const std::string& showtimeId) const;
    double totalSpentByCustomer(const std::string& customerId) const;
    std::vector<Ticket> ticketsByCustomer(const std::string& customerId) const;

    void loadSampleData();
    void saveData(const std::string& dataDir) const;
    void loadData(const std::string& dataDir);

    const std::unordered_map<std::string, Movie>& movies() const;
    const std::unordered_map<std::string, Room>& rooms() const;
    const std::unordered_map<std::string, Customer>& customers() const;
    const std::unordered_map<std::string, Showtime>& showtimes() const;
    const std::vector<Ticket>& tickets() const;
};
