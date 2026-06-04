#include "CinemaSystem.h"
#include "TicketPricingStrategy.h"

#include <cassert>
#include <cmath>
#include <iostream>

namespace {
bool closeEnough(double a, double b) {
    return std::fabs(a - b) < 0.001;
}

template <typename Fn>
void expectThrows(Fn fn) {
    bool thrown = false;
    try {
        fn();
    } catch (const std::exception&) {
        thrown = true;
    }
    assert(thrown);
}
}

int main() {
    CinemaSystem system;

    // 1. Add movie successfully.
    system.addMovie(Movie("M001", "Dune 2", "Sci-fi", 166, 13, MovieStatus::Showing));
    assert(system.movies().size() == 1);

    // 2. Duplicate movie ID throws.
    expectThrows([&] {
        system.addMovie(Movie("M001", "Duplicate", "Sci-fi", 120, 13, MovieStatus::Showing));
    });

    system.addRoom(Room("P01", "VIP Room", 5, 8, RoomType::VIP));
    system.addCustomer(Customer("C001", "Adult Customer", 22, "0901", MemberLevel::Gold));
    system.addCustomer(Customer("C002", "Young Customer", 12, "0902", MemberLevel::Regular));

    // 3. Add valid showtime.
    system.addShowtime(Showtime("S001", "M001", "P01", "2026-05-25", "19:30", 90000));
    assert(system.showtimes().size() == 1);

    // 4. Conflicting showtime throws.
    expectThrows([&] {
        system.addShowtime(Showtime("S002", "M001", "P01", "2026-05-25", "20:00", 90000));
    });

    system.addDiscount(std::make_shared<PercentageDiscount>("SALE10", 10));
    system.addDiscount(std::make_shared<FixedAmountDiscount>("FIX20K", 20000));
    system.addDiscount(std::make_shared<MembershipDiscount>("GOLD", MemberLevel::Gold, 15));

    // 5. Sell available seat successfully.
    Ticket sold = system.sellTicket("S001", "C001", "A1", "Adult", "");
    assert(sold.getSeatCode() == "A1");

    // 6. Already booked seat throws.
    expectThrows([&] {
        system.sellTicket("S001", "C001", "A1", "Adult", "");
    });

    // 7. Customer below age restriction throws.
    expectThrows([&] {
        system.sellTicket("S001", "C002", "A2", "Adult", "");
    });

    // 8. Child price is correct.
    ChildPricing child;
    assert(closeEnough(child.calculatePrice(100000), 70000));

    // 9. Student price is correct.
    StudentPricing student;
    assert(closeEnough(student.calculatePrice(100000), 80000));

    // 10. Percentage discount is applied correctly after room surcharge.
    Ticket discounted = system.sellTicket("S001", "C001", "A2", "Adult", "SALE10");
    assert(closeEnough(discounted.getFinalPrice(), 99000));

    Ticket fixed = system.sellTicket("S001", "C001", "A3", "Adult", "FIX20K");
    assert(closeEnough(fixed.getFinalPrice(), 90000));

    Ticket member = system.sellTicket("S001", "C001", "A4", "Adult", "GOLD");
    assert(closeEnough(member.getFinalPrice(), 93500));

    expectThrows([&] {
        system.sellTicket("S001", "C001", "A5", "Adult", "NOPE");
    });

    CinemaSystem sample;
    sample.loadSampleData();
    assert(sample.movies().size() == 5);
    assert(sample.rooms().size() == 3);
    assert(sample.showtimes().size() == 6);
    assert(sample.customers().size() == 10);
    assert(sample.tickets().size() == 20);
    assert(sample.totalTicketsSold() == 20);
    assert(!sample.revenueByDate().empty());
    assert(!sample.topMoviesByRevenue(3).empty());

    std::cout << "All basic tests passed.\n";
    return 0;
}
