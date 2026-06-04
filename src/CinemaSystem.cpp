#include "CinemaSystem.h"

#include "TicketPricingStrategy.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace {
std::string ticketId(int number) {
    std::ostringstream out;
    out << 'T' << std::setw(4) << std::setfill('0') << number;
    return out.str();
}

bool overlaps(int aStart, int aEnd, int bStart, int bEnd) {
    return aStart < bEnd && bStart < aEnd;
}

template <typename Container, typename Predicate, typename Mapper>
auto findAllMapped(const Container& items, Predicate predicate, Mapper mapper) {
    using ResultType = decltype(mapper(*items.begin()));
    std::vector<ResultType> result;
    for (const auto& item : items) {
        if (predicate(item)) {
            result.push_back(mapper(item));
        }
    }
    return result;
}
}

const Movie& CinemaSystem::requireMovie(const std::string& movieId) const {
    auto it = movies_.find(movieId);
    if (it == movies_.end()) {
        throw std::runtime_error("Movie does not exist: " + movieId);
    }
    return it->second;
}

const Room& CinemaSystem::requireRoom(const std::string& roomId) const {
    auto it = rooms_.find(roomId);
    if (it == rooms_.end()) {
        throw std::runtime_error("Room does not exist: " + roomId);
    }
    return it->second;
}

const Customer& CinemaSystem::requireCustomer(const std::string& customerId) const {
    auto it = customers_.find(customerId);
    if (it == customers_.end()) {
        throw std::runtime_error("Customer does not exist: " + customerId);
    }
    return it->second;
}

Showtime& CinemaSystem::requireShowtime(const std::string& showtimeId) {
    auto it = showtimes_.find(showtimeId);
    if (it == showtimes_.end()) {
        throw std::runtime_error("Showtime does not exist: " + showtimeId);
    }
    return it->second;
}

const Showtime& CinemaSystem::requireShowtime(const std::string& showtimeId) const {
    auto it = showtimes_.find(showtimeId);
    if (it == showtimes_.end()) {
        throw std::runtime_error("Showtime does not exist: " + showtimeId);
    }
    return it->second;
}

void CinemaSystem::addMovie(const Movie& movie) {
    if (!movies_.emplace(movie.getId(), movie).second) {
        throw std::runtime_error("Movie ID already exists: " + movie.getId());
    }
}

void CinemaSystem::updateMovie(const std::string& id, const std::string& title,
                               const std::string& genre, int duration, int ageRestriction) {
    auto it = movies_.find(id);
    if (it == movies_.end()) {
        throw std::runtime_error("Movie does not exist: " + id);
    }
    it->second.updateInfo(title, genre, duration, ageRestriction);
}

void CinemaSystem::stopMovie(const std::string& id) {
    auto it = movies_.find(id);
    if (it == movies_.end()) {
        throw std::runtime_error("Movie does not exist: " + id);
    }
    it->second.stopShowing();
}

std::vector<Movie> CinemaSystem::searchMoviesByName(const std::string& keyword) const {
    return findAllMapped(
        movies_,
        [&](const auto& item) {
            return item.second.getTitle().find(keyword) != std::string::npos;
        },
        [](const auto& item) {
            return item.second;
        }
    );
}

std::vector<Movie> CinemaSystem::filterMoviesByGenre(const std::string& genre) const {
    return findAllMapped(
        movies_,
        [&](const auto& item) {
            return item.second.getGenre() == genre;
        },
        [](const auto& item) {
            return item.second;
        }
    );
}

std::vector<Movie> CinemaSystem::showingMovies() const {
    auto result = findAllMapped(
        movies_,
        [](const auto& item) {
            return item.second.isShowing();
        },
        [](const auto& item) {
            return item.second;
        }
    );
    std::sort(result.begin(), result.end(),
              [](const Movie& a, const Movie& b) {
                  return a.getTitle() < b.getTitle();
              });
    return result;
}

void CinemaSystem::addRoom(const Room& room) {
    if (!rooms_.emplace(room.getId(), room).second) {
        throw std::runtime_error("Room ID already exists: " + room.getId());
    }
}

void CinemaSystem::updateRoom(const std::string& id, const std::string& name,
                              int rows, int seatsPerRow, RoomType type) {
    auto it = rooms_.find(id);
    if (it == rooms_.end()) {
        throw std::runtime_error("Room does not exist: " + id);
    }
    it->second.updateInfo(name, rows, seatsPerRow, type);
}

bool CinemaSystem::roomExists(const std::string& id) const {
    return rooms_.count(id) > 0;
}

void CinemaSystem::addCustomer(const Customer& customer) {
    if (!customers_.emplace(customer.getId(), customer).second) {
        throw std::runtime_error("Customer ID already exists: " + customer.getId());
    }
}

const Customer* CinemaSystem::findCustomerByPhone(const std::string& phone) const {
    auto it = std::find_if(customers_.begin(), customers_.end(),
                           [&](const auto& item) { return item.second.getPhone() == phone; });
    return it == customers_.end() ? nullptr : &it->second;
}

void CinemaSystem::addShowtime(const Showtime& showtime) {
    if (showtimes_.count(showtime.getId()) > 0) {
        throw std::runtime_error("Showtime ID already exists: " + showtime.getId());
    }
    const Movie& movie = requireMovie(showtime.getMovieId());
    requireRoom(showtime.getRoomId());

    int newStart = showtime.startMinutes();
    int newEnd = newStart + movie.getDurationMinutes() + 15;
    for (const auto& [id, existing] : showtimes_) {
        if (existing.getRoomId() == showtime.getRoomId() && existing.getDate() == showtime.getDate()) {
            const Movie& existingMovie = requireMovie(existing.getMovieId());
            int existingStart = existing.startMinutes();
            int existingEnd = existingStart + existingMovie.getDurationMinutes() + 15;
            if (overlaps(newStart, newEnd, existingStart, existingEnd)) {
                throw std::runtime_error("Showtime conflicts with another showtime in room " + showtime.getRoomId());
            }
        }
    }
    showtimes_.emplace(showtime.getId(), showtime);
}

std::vector<Showtime> CinemaSystem::showtimesByDate(const std::string& date) const {
    auto result = findAllMapped(
        showtimes_,
        [&](const auto& item) {
            return item.second.getDate() == date;
        },
        [](const auto& item) {
            return item.second;
        }
    );
    std::sort(result.begin(), result.end(),
              [](const Showtime& a, const Showtime& b) {
                  return a.getStartTime() < b.getStartTime();
              });
    return result;
}

std::vector<Showtime> CinemaSystem::showtimesByMovie(const std::string& movieId) const {
    return findAllMapped(
        showtimes_,
        [&](const auto& item) {
            return item.second.getMovieId() == movieId;
        },
        [](const auto& item) {
            return item.second;
        }
    );
}

void CinemaSystem::addDiscount(std::shared_ptr<DiscountPolicy> discount) {
    discounts_[discount->getCode()] = std::move(discount);
}

Ticket CinemaSystem::sellTicket(const std::string& showtimeId, const std::string& customerId,
                                const std::string& seatCode, const std::string& ticketType,
                                const std::string& discountCode) {
    Showtime& showtime = requireShowtime(showtimeId);
    const Movie& movie = requireMovie(showtime.getMovieId());
    const Room& room = requireRoom(showtime.getRoomId());
    const Customer& customer = requireCustomer(customerId);

    if (!room.hasSeat(seatCode)) {
        throw std::runtime_error("Seat does not exist in room: " + seatCode);
    }
    if (showtime.isSeatBooked(seatCode)) {
        throw std::runtime_error("Seat " + seatCode + " is already booked.");
    }
    if (customer.getAge() < movie.getAgeRestriction()) {
        throw std::runtime_error("Customer age is lower than movie age restriction.");
    }

    auto pricing = createPricingStrategy(ticketType);
    double price = pricing->calculatePrice(showtime.getBasePrice()) + room.surcharge();

    if (!discountCode.empty()) {
        auto it = discounts_.find(discountCode);
        if (it == discounts_.end()) {
            throw std::runtime_error("Discount code does not exist: " + discountCode);
        }
        price = it->second->applyDiscount(price, customer);
    }

    showtime.bookSeat(seatCode);
    Ticket ticket(ticketId(nextTicketNumber_++), customerId, showtimeId, seatCode,
                  pricing->getName(), discountCode, price);
    tickets_.push_back(ticket);
    return ticket;
}

int CinemaSystem::totalTicketsSold() const {
    return static_cast<int>(tickets_.size());
}

double CinemaSystem::totalRevenue() const {
    double total = 0.0;
    for (const auto& ticket : tickets_) {
        total += ticket.getFinalPrice();
    }
    return total;
}

std::vector<std::pair<std::string, double>> CinemaSystem::revenueByMovie() const {
    std::unordered_map<std::string, double> totals;
    for (const auto& ticket : tickets_) {
        const Showtime& showtime = requireShowtime(ticket.getShowtimeId());
        totals[showtime.getMovieId()] += ticket.getFinalPrice();
    }

    std::vector<std::pair<std::string, double>> result;
    for (const auto& [movieId, total] : totals) {
        result.emplace_back(requireMovie(movieId).getTitle(), total);
    }
    std::sort(result.begin(), result.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });
    return result;
}

std::vector<std::pair<std::string, double>> CinemaSystem::revenueByDate() const {
    std::unordered_map<std::string, double> totals;
    for (const auto& ticket : tickets_) {
        const Showtime& showtime = requireShowtime(ticket.getShowtimeId());
        totals[showtime.getDate()] += ticket.getFinalPrice();
    }

    std::vector<std::pair<std::string, double>> result(totals.begin(), totals.end());
    std::sort(result.begin(), result.end(), [](const auto& a, const auto& b) {
        return a.first < b.first;
    });
    return result;
}

std::vector<std::pair<std::string, double>> CinemaSystem::topMoviesByRevenue(int limit) const {
    auto result = revenueByMovie();
    if (static_cast<int>(result.size()) > limit) {
        result.resize(limit);
    }
    return result;
}

double CinemaSystem::occupancyRate(const std::string& showtimeId) const {
    const Showtime& showtime = requireShowtime(showtimeId);
    const Room& room = requireRoom(showtime.getRoomId());
    return room.capacity() == 0 ? 0.0 : static_cast<double>(showtime.getBookedSeats().size()) / room.capacity();
}

double CinemaSystem::totalSpentByCustomer(const std::string& customerId) const {
    double total = 0.0;
    for (const auto& ticket : tickets_) {
        if (ticket.getCustomerId() == customerId) {
            total += ticket.getFinalPrice();
        }
    }
    return total;
}

std::vector<Ticket> CinemaSystem::ticketsByCustomer(const std::string& customerId) const {
    return findAllMapped(
        tickets_,
        [&](const Ticket& ticket) {
            return ticket.getCustomerId() == customerId;
        },
        [](const Ticket& ticket) {
            return ticket;
        }
    );
}

void CinemaSystem::loadSampleData() {
    movies_.clear();
    rooms_.clear();
    customers_.clear();
    showtimes_.clear();
    discounts_.clear();
    tickets_.clear();
    nextTicketNumber_ = 1;

    addMovie(Movie("M001", "Dune 2", "Sci-fi", 166, 13, MovieStatus::Showing));
    addMovie(Movie("M002", "Inside Out 2", "Animation", 96, 0, MovieStatus::Showing));
    addMovie(Movie("M003", "Conan Movie", "Detective", 110, 13, MovieStatus::Showing));
    addMovie(Movie("M004", "Oppenheimer", "Drama", 180, 16, MovieStatus::Showing));
    addMovie(Movie("M005", "Avengers", "Action", 143, 13, MovieStatus::Showing));

    addRoom(Room("P01", "Room 1", 5, 8, RoomType::VIP));
    addRoom(Room("P02", "Room 2", 6, 10, RoomType::Standard));
    addRoom(Room("P03", "Room 3", 7, 10, RoomType::IMAX));

    addCustomer(Customer("C001", "Nguyen Van A", 22, "0900000001", MemberLevel::Gold));
    addCustomer(Customer("C002", "Tran Thi B", 17, "0900000002", MemberLevel::Silver));
    addCustomer(Customer("C003", "Le Van C", 12, "0900000003", MemberLevel::Regular));
    addCustomer(Customer("C004", "Pham Thi D", 19, "0900000004", MemberLevel::Gold));
    addCustomer(Customer("C005", "Hoang Van E", 25, "0900000005", MemberLevel::Regular));
    addCustomer(Customer("C006", "Do Thi F", 30, "0900000006", MemberLevel::Silver));
    addCustomer(Customer("C007", "Bui Van G", 18, "0900000007", MemberLevel::Regular));
    addCustomer(Customer("C008", "Dang Thi H", 21, "0900000008", MemberLevel::Gold));
    addCustomer(Customer("C009", "Vu Van I", 16, "0900000009", MemberLevel::Silver));
    addCustomer(Customer("C010", "Ngo Thi K", 28, "0900000010", MemberLevel::Regular));

    addShowtime(Showtime("S001", "M001", "P01", "2026-05-25", "19:30", 90000));
    addShowtime(Showtime("S002", "M002", "P02", "2026-05-25", "18:00", 70000));
    addShowtime(Showtime("S003", "M003", "P03", "2026-05-25", "20:00", 85000));
    addShowtime(Showtime("S004", "M004", "P02", "2026-05-26", "19:00", 95000));
    addShowtime(Showtime("S005", "M005", "P01", "2026-05-26", "18:30", 90000));
    addShowtime(Showtime("S006", "M001", "P03", "2026-05-26", "21:00", 100000));

    addDiscount(std::make_shared<PercentageDiscount>("SALE10", 10));
    addDiscount(std::make_shared<FixedAmountDiscount>("FIX20K", 20000));
    addDiscount(std::make_shared<MembershipDiscount>("GOLD", MemberLevel::Gold, 15));

    sellTicket("S001", "C001", "A1", "Adult", "GOLD");
    sellTicket("S001", "C002", "A2", "Student", "SALE10");
    sellTicket("S001", "C004", "A3", "Adult", "");
    sellTicket("S002", "C003", "B1", "Child", "");
    sellTicket("S002", "C005", "B2", "Adult", "FIX20K");
    sellTicket("S002", "C006", "B3", "Adult", "");
    sellTicket("S003", "C001", "C1", "Adult", "SALE10");
    sellTicket("S003", "C007", "C2", "Student", "");
    sellTicket("S003", "C008", "C3", "Adult", "GOLD");
    sellTicket("S004", "C005", "D1", "Adult", "");
    sellTicket("S004", "C006", "D2", "Adult", "SALE10");
    sellTicket("S004", "C010", "D3", "Adult", "FIX20K");
    sellTicket("S005", "C001", "E1", "Adult", "GOLD");
    sellTicket("S005", "C002", "E2", "Student", "");
    sellTicket("S005", "C004", "E3", "Adult", "SALE10");
    sellTicket("S006", "C005", "A1", "Adult", "");
    sellTicket("S006", "C006", "A2", "Adult", "FIX20K");
    sellTicket("S006", "C007", "A3", "Student", "");
    sellTicket("S006", "C008", "A4", "Adult", "GOLD");
    sellTicket("S006", "C010", "A5", "Adult", "SALE10");
}

void CinemaSystem::saveData(const std::string& dataDir) const {
    std::filesystem::create_directories(dataDir);

    json moviesJson = json::array();
    for (const auto& [id, movie] : movies_) {
        moviesJson.push_back({
            {"id", movie.getId()},
            {"title", movie.getTitle()},
            {"genre", movie.getGenre()},
            {"durationMinutes", movie.getDurationMinutes()},
            {"ageRestriction", movie.getAgeRestriction()},
            {"status", toString(movie.getStatus())}
        });
    }
    std::ofstream moviesFile(dataDir + "/movies.json");
    moviesFile << moviesJson.dump(4);

    json roomsJson = json::array();
    for (const auto& [id, room] : rooms_) {
        roomsJson.push_back({
            {"id", room.getId()},
            {"name", room.getName()},
            {"rows", room.getRows()},
            {"seatsPerRow", room.getSeatsPerRow()},
            {"type", toString(room.getType())}
        });
    }
    std::ofstream roomsFile(dataDir + "/rooms.json");
    roomsFile << roomsJson.dump(4);

    json customersJson = json::array();
    for (const auto& [id, customer] : customers_) {
        customersJson.push_back({
            {"id", customer.getId()},
            {"fullName", customer.getFullName()},
            {"age", customer.getAge()},
            {"phone", customer.getPhone()},
            {"memberLevel", toString(customer.getMemberLevel())}
        });
    }
    std::ofstream customersFile(dataDir + "/customers.json");
    customersFile << customersJson.dump(4);

    json showtimesJson = json::array();
    for (const auto& [id, showtime] : showtimes_) {
        json bookedSeatsJson = json::array();
        for (const auto& seat : showtime.getBookedSeats()) {
            bookedSeatsJson.push_back(seat);
        }
        showtimesJson.push_back({
            {"id", showtime.getId()},
            {"movieId", showtime.getMovieId()},
            {"roomId", showtime.getRoomId()},
            {"date", showtime.getDate()},
            {"startTime", showtime.getStartTime()},
            {"basePrice", showtime.getBasePrice()},
            {"bookedSeats", bookedSeatsJson}
        });
    }
    std::ofstream showtimesFile(dataDir + "/showtimes.json");
    showtimesFile << showtimesJson.dump(4);

    json ticketsJson = json::array();
    for (const auto& ticket : tickets_) {
        ticketsJson.push_back({
            {"id", ticket.getId()},
            {"customerId", ticket.getCustomerId()},
            {"showtimeId", ticket.getShowtimeId()},
            {"seatCode", ticket.getSeatCode()},
            {"ticketType", ticket.getTicketType()},
            {"discountCode", ticket.getDiscountCode()},
            {"finalPrice", ticket.getFinalPrice()}
        });
    }
    std::ofstream ticketsFile(dataDir + "/tickets.json");
    ticketsFile << ticketsJson.dump(4);
}

void CinemaSystem::loadData(const std::string& dataDir) {
    movies_.clear();
    rooms_.clear();
    customers_.clear();
    showtimes_.clear();
    tickets_.clear();
    nextTicketNumber_ = 1;

    std::ifstream moviesFile(dataDir + "/movies.json");
    if (moviesFile) {
        json moviesJson;
        moviesFile >> moviesJson;
        for (const auto& item : moviesJson) {
            addMovie(Movie(
                item.at("id").get<std::string>(),
                item.at("title").get<std::string>(),
                item.at("genre").get<std::string>(),
                item.at("durationMinutes").get<int>(),
                item.at("ageRestriction").get<int>(),
                movieStatusFromString(item.at("status").get<std::string>())
            ));
        }
    }

    std::ifstream roomsFile(dataDir + "/rooms.json");
    if (roomsFile) {
        json roomsJson;
        roomsFile >> roomsJson;

        for (const auto& item : roomsJson) {
            addRoom(Room(
                item.at("id").get<std::string>(),
                item.at("name").get<std::string>(),
                item.at("rows").get<int>(),
                item.at("seatsPerRow").get<int>(),
                roomTypeFromString(item.at("type").get<std::string>())
            ));
        }
    }

    std::ifstream customersFile(dataDir + "/customers.json");
    if (customersFile) {
        json customersJson;
        customersFile >> customersJson;

        for (const auto& item : customersJson) {
            addCustomer(Customer(
                item.at("id").get<std::string>(),
                item.at("fullName").get<std::string>(),
                item.at("age").get<int>(),
                item.at("phone").get<std::string>(),
                memberLevelFromString(item.at("memberLevel").get<std::string>())
            ));
        }
    }

    std::ifstream showtimesFile(dataDir + "/showtimes.json");
    if (showtimesFile) {
        json showtimesJson;
        showtimesFile >> showtimesJson;

        for (const auto& item : showtimesJson) {
            Showtime showtime(
                item.at("id").get<std::string>(),
                item.at("movieId").get<std::string>(),
                item.at("roomId").get<std::string>(),
                item.at("date").get<std::string>(),
                item.at("startTime").get<std::string>(),
                item.at("basePrice").get<double>()
            );
            for (const auto& seat : item.at("bookedSeats")) {
                showtime.bookSeat(seat.get<std::string>());
            }
            showtimes_.emplace(showtime.getId(), showtime);
        }
    }

    std::ifstream ticketsFile(dataDir + "/tickets.json");
    if (ticketsFile) {
        json ticketsJson;
        ticketsFile >> ticketsJson;

        for (const auto& item : ticketsJson) {
            std::string ticketId = item.at("id").get<std::string>();

            tickets_.emplace_back(
                ticketId,
                item.at("customerId").get<std::string>(),
                item.at("showtimeId").get<std::string>(),
                item.at("seatCode").get<std::string>(),
                item.at("ticketType").get<std::string>(),
                item.at("discountCode").get<std::string>(),
                item.at("finalPrice").get<double>()
            );

            if (ticketId.size() > 1 && ticketId[0] == 'T') {
                nextTicketNumber_ = std::max(
                    nextTicketNumber_,
                    std::stoi(ticketId.substr(1)) + 1
                );
            }
        }
    }
    
    addDiscount(std::make_shared<PercentageDiscount>("SALE10", 10));
    addDiscount(std::make_shared<FixedAmountDiscount>("FIX20K", 20000));
    addDiscount(std::make_shared<MembershipDiscount>("GOLD", MemberLevel::Gold, 15));
}

const std::unordered_map<std::string, Movie>& CinemaSystem::movies() const { return movies_; }
const std::unordered_map<std::string, Room>& CinemaSystem::rooms() const { return rooms_; }
const std::unordered_map<std::string, Customer>& CinemaSystem::customers() const { return customers_; }
const std::unordered_map<std::string, Showtime>& CinemaSystem::showtimes() const { return showtimes_; }
const std::vector<Ticket>& CinemaSystem::tickets() const { return tickets_; }
