#include "CinemaSystem.h"

#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

namespace {
void clearInput() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readInt(const std::string& label) {
    std::cout << label;
    int value;
    std::cin >> value;
    clearInput();
    return value;
}

double readDouble(const std::string& label) {
    std::cout << label;
    double value;
    std::cin >> value;
    clearInput();
    return value;
}

std::string readLine(const std::string& label) {
    std::cout << label;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

RoomType readRoomType() {
    std::string type = readLine("Room type (Standard/VIP/IMAX): ");
    return roomTypeFromString(type);
}

MemberLevel readMemberLevel() {
    std::string level = readLine("Member level (Regular/Silver/Gold): ");
    return memberLevelFromString(level);
}

void printMovies(const std::vector<Movie>& movies) {
    for (const auto& movie : movies) {
        std::cout << movie.getId() << " | " << movie.getTitle() << " | "
                  << movie.getGenre() << " | " << movie.getDurationMinutes()
                  << " min | Age " << movie.getAgeRestriction() << " | "
                  << toString(movie.getStatus()) << '\n';
    }
}

void printRooms(const CinemaSystem& system) {
    for (const auto& [id, room] : system.rooms()) {
        std::cout << room.getId() << " | " << room.getName() << " | "
                  << toString(room.getType()) << " | " << room.getRows()
                  << "x" << room.getSeatsPerRow() << " | Capacity "
                  << room.capacity() << '\n';
    }
}

void printCustomers(const CinemaSystem& system) {
    for (const auto& [id, customer] : system.customers()) {
        std::cout << customer.getId() << " | " << customer.getFullName()
                  << " | Age " << customer.getAge() << " | " << customer.getPhone()
                  << " | " << toString(customer.getMemberLevel()) << '\n';
    }
}

void printShowtimes(const std::vector<Showtime>& showtimes) {
    for (const auto& showtime : showtimes) {
        std::cout << showtime.getId() << " | Movie " << showtime.getMovieId()
                  << " | Room " << showtime.getRoomId() << " | "
                  << showtime.getDate() << ' ' << showtime.getStartTime()
                  << " | Base " << showtime.getBasePrice()
                  << " | Booked " << showtime.getBookedSeats().size() << '\n';
    }
}

void printAllShowtimes(const CinemaSystem& system) {
    for (const auto& [id, showtime] : system.showtimes()) {
        printShowtimes({showtime});
    }
}

void printSeatMap(const Room& room, const Showtime* showtime) {
    std::cout << "\nSeat map for " << room.getId() << " - " << room.getName() << '\n';
    for (int r = 0; r < room.getRows(); ++r) {
        char row = static_cast<char>('A' + r);
        for (int n = 1; n <= room.getSeatsPerRow(); ++n) {
            std::string code = std::string(1, row) + std::to_string(n);
            bool booked = showtime != nullptr && showtime->isSeatBooked(code);
            std::cout << std::setw(4) << (booked ? "XX" : code);
        }
        std::cout << '\n';
    }
}

void movieMenu(CinemaSystem& system) {
    while (true) {
        std::cout << "\n----- Movie Management -----\n"
                  << "1. Add movie\n2. Update movie\n3. Stop showing movie\n"
                  << "4. Search movie by name\n5. Filter movie by genre\n"
                  << "6. List all showing movies\n0. Back\nChoose: ";
        int choice;
        std::cin >> choice;
        clearInput();

        try {
            if (choice == 0) return;
            if (choice == 1) {
                system.addMovie(Movie(readLine("ID: "), readLine("Title: "), readLine("Genre: "),
                                      readInt("Duration minutes: "), readInt("Age restriction: "),
                                      MovieStatus::Showing));
                std::cout << "Added movie.\n";
            } else if (choice == 2) {
                system.updateMovie(readLine("ID: "), readLine("New title: "), readLine("New genre: "),
                                   readInt("New duration minutes: "), readInt("New age restriction: "));
                std::cout << "Updated movie.\n";
            } else if (choice == 3) {
                system.stopMovie(readLine("ID: "));
                std::cout << "Stopped movie.\n";
            } else if (choice == 4) {
                printMovies(system.searchMoviesByName(readLine("Keyword: ")));
            } else if (choice == 5) {
                printMovies(system.filterMoviesByGenre(readLine("Genre: ")));
            } else if (choice == 6) {
                printMovies(system.showingMovies());
            }
        } catch (const std::exception& ex) {
            std::cout << "Error: " << ex.what() << '\n';
        }
    }
}

void roomMenu(CinemaSystem& system) {
    while (true) {
        std::cout << "\n----- Room Management -----\n"
                  << "1. Add room\n2. Update room\n3. List rooms\n"
                  << "4. Show room seat map\n5. Check room exists\n0. Back\nChoose: ";
        int choice;
        std::cin >> choice;
        clearInput();

        try {
            if (choice == 0) return;
            if (choice == 1) {
                system.addRoom(Room(readLine("ID: "), readLine("Name: "),
                                    readInt("Rows: "), readInt("Seats per row: "), readRoomType()));
                std::cout << "Added room.\n";
            } else if (choice == 2) {
                system.updateRoom(readLine("ID: "), readLine("New name: "),
                                  readInt("Rows: "), readInt("Seats per row: "), readRoomType());
                std::cout << "Updated room.\n";
            } else if (choice == 3) {
                printRooms(system);
            } else if (choice == 4) {
                std::string id = readLine("Room ID: ");
                auto it = system.rooms().find(id);
                if (it == system.rooms().end()) {
                    std::cout << "Room not found.\n";
                } else {
                    printSeatMap(it->second, nullptr);
                }
            } else if (choice == 5) {
                std::cout << (system.roomExists(readLine("Room ID: ")) ? "Room exists.\n" : "Room does not exist.\n");
            }
        } catch (const std::exception& ex) {
            std::cout << "Error: " << ex.what() << '\n';
        }
    }
}

void showtimeMenu(CinemaSystem& system) {
    while (true) {
        std::cout << "\n----- Showtime Management -----\n"
                  << "1. Add showtime\n2. List by date\n3. List by movie\n"
                  << "4. List all showtimes\n5. Show seat map by showtime\n0. Back\nChoose: ";
        int choice;
        std::cin >> choice;
        clearInput();

        try {
            if (choice == 0) return;
            if (choice == 1) {
                system.addShowtime(Showtime(readLine("ID: "), readLine("Movie ID: "), readLine("Room ID: "),
                                            readLine("Date (YYYY-MM-DD): "), readLine("Start time (HH:MM): "),
                                            readDouble("Base price: ")));
                std::cout << "Added showtime.\n";
            } else if (choice == 2) {
                printShowtimes(system.showtimesByDate(readLine("Date (YYYY-MM-DD): ")));
            } else if (choice == 3) {
                printShowtimes(system.showtimesByMovie(readLine("Movie ID: ")));
            } else if (choice == 4) {
                printAllShowtimes(system);
            } else if (choice == 5) {
                std::string id = readLine("Showtime ID: ");
                auto sit = system.showtimes().find(id);
                if (sit == system.showtimes().end()) {
                    std::cout << "Showtime not found.\n";
                    continue;
                }
                auto rit = system.rooms().find(sit->second.getRoomId());
                if (rit == system.rooms().end()) {
                    std::cout << "Room not found.\n";
                    continue;
                }
                printSeatMap(rit->second, &sit->second);
            }
        } catch (const std::exception& ex) {
            std::cout << "Error: " << ex.what() << '\n';
        }
    }
}

void customerMenu(CinemaSystem& system) {
    while (true) {
        std::cout << "\n----- Customer Management -----\n"
                  << "1. Add customer\n2. Find by phone\n3. List customers\n"
                  << "4. Ticket history\n5. Total spent\n0. Back\nChoose: ";
        int choice;
        std::cin >> choice;
        clearInput();

        try {
            if (choice == 0) return;
            if (choice == 1) {
                system.addCustomer(Customer(readLine("ID: "), readLine("Full name: "),
                                            readInt("Age: "), readLine("Phone: "), readMemberLevel()));
                std::cout << "Added customer.\n";
            } else if (choice == 2) {
                const Customer* customer = system.findCustomerByPhone(readLine("Phone: "));
                if (customer == nullptr) {
                    std::cout << "Customer not found.\n";
                } else {
                    std::cout << customer->getId() << " | " << customer->getFullName() << '\n';
                }
            } else if (choice == 3) {
                printCustomers(system);
            } else if (choice == 4) {
                for (const auto& ticket : system.ticketsByCustomer(readLine("Customer ID: "))) {
                    std::cout << ticket.getId() << " | " << ticket.getShowtimeId()
                              << " | " << ticket.getSeatCode() << " | "
                              << ticket.getFinalPrice() << '\n';
                }
            } else if (choice == 5) {
                std::cout << "Total spent: " << system.totalSpentByCustomer(readLine("Customer ID: ")) << " VND\n";
            }
        } catch (const std::exception& ex) {
            std::cout << "Error: " << ex.what() << '\n';
        }
    }
}

void sellTicketMenu(CinemaSystem& system) {
    try {
        Ticket ticket = system.sellTicket(readLine("Showtime ID: "), readLine("Customer ID: "),
                                          readLine("Seat: "), readLine("Ticket type (Adult/Child/Student): "),
                                          readLine("Discount code (empty if none): "));
        std::cout << "\n========= TICKET =========\n"
                  << "Ticket ID: " << ticket.getId() << '\n'
                  << "Customer ID: " << ticket.getCustomerId() << '\n'
                  << "Showtime ID: " << ticket.getShowtimeId() << '\n'
                  << "Seat: " << ticket.getSeatCode() << '\n'
                  << "Ticket type: " << ticket.getTicketType() << '\n'
                  << "Discount: " << ticket.getDiscountCode() << '\n'
                  << "Final price: " << ticket.getFinalPrice() << "\n"
                  << "==========================\n";
    } catch (const std::exception& ex) {
        std::cout << "Error: " << ex.what() << '\n';
    }
}

void printTickets(const CinemaSystem& system) {
    for (const auto& ticket : system.tickets()) {
        std::cout << ticket.getId() << " | Customer " << ticket.getCustomerId()
                  << " | Showtime " << ticket.getShowtimeId()
                  << " | Seat " << ticket.getSeatCode()
                  << " | " << ticket.getTicketType()
                  << " | " << ticket.getFinalPrice() << " VND\n";
    }
}

void revenueReport(const CinemaSystem& system) {
    std::cout << "\n========= REVENUE REPORT =========\n"
              << "Total tickets sold: " << system.totalTicketsSold() << '\n'
              << "Total revenue: " << std::fixed << std::setprecision(0)
              << system.totalRevenue() << " VND\n\nRevenue by movie:\n";
    for (const auto& [movie, revenue] : system.revenueByMovie()) {
        std::cout << "- " << movie << ": " << revenue << " VND\n";
    }
    std::cout << "\nRevenue by date:\n";
    for (const auto& [date, revenue] : system.revenueByDate()) {
        std::cout << "- " << date << ": " << revenue << " VND\n";
    }
    std::cout << "\nTop 3 movies:\n";
    for (const auto& [movie, revenue] : system.topMoviesByRevenue(3)) {
        std::cout << "- " << movie << ": " << revenue << " VND\n";
    }
    std::cout << "\nOccupancy:\n";
    for (const auto& [id, showtime] : system.showtimes()) {
        std::cout << "- " << id << ": " << system.occupancyRate(id) * 100.0 << "%\n";
    }
    std::cout << "==================================\n";
}
}

int main() {
    CinemaSystem system;
    system.loadSampleData();

    while (true) {
        std::cout << "\n========== CINEMA MANAGEMENT ==========\n"
                  << "1. Movie management\n"
                  << "2. Room management\n"
                  << "3. Showtime management\n"
                  << "4. Customer management\n"
                  << "5. Sell ticket\n"
                  << "6. View tickets\n"
                  << "7. Revenue report\n"
                  << "8. Save data\n"
                  << "9. Load data\n"
                  << "0. Exit\n"
                  << "=======================================\nChoose: ";
        int choice;
        std::cin >> choice;
        clearInput();

        try {
            if (choice == 0) break;
            if (choice == 1) movieMenu(system);
            else if (choice == 2) roomMenu(system);
            else if (choice == 3) showtimeMenu(system);
            else if (choice == 4) customerMenu(system);
            else if (choice == 5) sellTicketMenu(system);
            else if (choice == 6) printTickets(system);
            else if (choice == 7) revenueReport(system);
            else if (choice == 8) {
                system.saveData("data");
                std::cout << "Saved data.\n";
            } else if (choice == 9) {
                system.loadData("data");
                std::cout << "Loaded data.\n";
            }
        } catch (const std::exception& ex) {
            std::cout << "Error: " << ex.what() << '\n';
        }
    }

    return 0;
}
