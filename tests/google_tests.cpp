#include "CinemaSystem.h"
#include "TicketPricingStrategy.h"

#include <gtest/gtest.h>

namespace {
CinemaSystem makeBaseSystem(int customerAge = 22) {
    CinemaSystem system;
    system.addMovie(Movie("M001", "Dune 2", "Sci-fi", 166, 13, MovieStatus::Showing));
    system.addRoom(Room("P01", "VIP Room", 5, 8, RoomType::VIP));
    system.addCustomer(Customer("C001", "Test Customer", customerAge, "0901", MemberLevel::Gold));
    system.addShowtime(Showtime("S001", "M001", "P01", "2026-05-25", "19:30", 90000));
    return system;
}
}

TEST(MovieManagementTest, AddMovieSuccessfully) {
    CinemaSystem system;

    system.addMovie(Movie("M001", "Dune 2", "Sci-fi", 166, 13, MovieStatus::Showing));

    EXPECT_EQ(system.movies().size(), 1);
}

TEST(MovieManagementTest, DuplicateMovieThrows) {
    CinemaSystem system;

    system.addMovie(Movie("M001", "Dune 2", "Sci-fi", 166, 13, MovieStatus::Showing));

    EXPECT_THROW(
        system.addMovie(Movie("M001", "Duplicate", "Sci-fi", 120, 13, MovieStatus::Showing)),
        std::runtime_error
    );
}

TEST(ShowtimeTest, AddValidShowtimeSuccessfully) {
    CinemaSystem system;

    system.addMovie(Movie("M001", "Dune 2", "Sci-fi", 166, 13, MovieStatus::Showing));
    system.addRoom(Room("P01", "VIP Room", 5, 8, RoomType::VIP));
    system.addShowtime(Showtime("S001", "M001", "P01", "2026-05-25", "19:30", 90000));

    EXPECT_EQ(system.showtimes().size(), 1);
    EXPECT_EQ(system.showtimes().at("S001").getMovieId(), "M001");
}

TEST(ShowtimeTest, ConflictShowtimeThrows) {
    CinemaSystem system;

    system.addMovie(Movie("M001", "Dune 2", "Sci-fi", 166, 13, MovieStatus::Showing));
    system.addRoom(Room("P01", "VIP Room", 5, 8, RoomType::VIP));

    system.addShowtime(Showtime("S001", "M001", "P01", "2026-05-25", "19:30", 90000));

    EXPECT_THROW(
        system.addShowtime(Showtime("S002", "M001", "P01", "2026-05-25", "20:00", 90000)),
        std::runtime_error
    );
}

TEST(TicketTest, SellAvailableSeatSuccessfully) {
    CinemaSystem system = makeBaseSystem();

    Ticket ticket = system.sellTicket("S001", "C001", "A1", "Adult", "");

    EXPECT_EQ(ticket.getSeatCode(), "A1");
    EXPECT_EQ(system.totalTicketsSold(), 1);
}

TEST(TicketTest, SellBookedSeatThrows) {
    CinemaSystem system = makeBaseSystem();

    system.sellTicket("S001", "C001", "A1", "Adult", "");

    EXPECT_THROW(
        system.sellTicket("S001", "C001", "A1", "Adult", ""),
        std::runtime_error
    );
}

TEST(TicketTest, UnderageCustomerThrows) {
    CinemaSystem system = makeBaseSystem(12);

    EXPECT_THROW(
        system.sellTicket("S001", "C001", "A1", "Adult", ""),
        std::runtime_error
    );
}

TEST(PricingTest, ChildPriceCorrect) {
    ChildPricing child;

    EXPECT_DOUBLE_EQ(child.calculatePrice(100000), 70000);
}

TEST(PricingTest, StudentPriceCorrect) {
    StudentPricing student;

    EXPECT_DOUBLE_EQ(student.calculatePrice(100000), 80000);
}

TEST(DiscountTest, PercentageDiscountAppliedCorrectly) {
    CinemaSystem system = makeBaseSystem();
    system.addDiscount(std::make_shared<PercentageDiscount>("SALE10", 10));

    Ticket ticket = system.sellTicket("S001", "C001", "A1", "Adult", "SALE10");

    EXPECT_DOUBLE_EQ(ticket.getFinalPrice(), 99000);
}

TEST(ShowtimeTest, MissingRoomThrows) {
    CinemaSystem system;
    system.addMovie(Movie("M001", "Dune 2", "Sci-fi", 166, 13, MovieStatus::Showing));

    EXPECT_THROW(
        system.addShowtime(Showtime("S001", "M001", "P99", "2026-05-25", "19:30", 90000)),
        std::runtime_error
    );
}

TEST(TicketTest, InvalidSeatThrows) {
    CinemaSystem system = makeBaseSystem();

    EXPECT_THROW(
        system.sellTicket("S001", "C001", "Z99", "Adult", ""),
        std::runtime_error
    );
}

TEST(DiscountTest, InvalidDiscountCodeThrows) {
    CinemaSystem system = makeBaseSystem();

    EXPECT_THROW(
        system.sellTicket("S001", "C001", "A1", "Adult", "INVALID"),
        std::runtime_error
    );
}

TEST(DiscountTest, FixedDiscountCannotMakePriceNegative) {
    CinemaSystem system = makeBaseSystem();
    system.addDiscount(std::make_shared<FixedAmountDiscount>("BIG", 200000));

    Ticket ticket = system.sellTicket("S001", "C001", "A1", "Adult", "BIG");

    EXPECT_DOUBLE_EQ(ticket.getFinalPrice(), 0);
}

TEST(SampleDataTest, LoadSampleDataHasRequiredCounts) {
    CinemaSystem system;
    system.loadSampleData();

    EXPECT_EQ(system.movies().size(), 5);
    EXPECT_EQ(system.rooms().size(), 3);
    EXPECT_EQ(system.showtimes().size(), 6);
    EXPECT_EQ(system.customers().size(), 10);
    EXPECT_EQ(system.tickets().size(), 20);
}

TEST(RevenueTest, SampleDataRevenueIsAvailable) {
    CinemaSystem system;
    system.loadSampleData();

    EXPECT_EQ(system.totalTicketsSold(), 20);
    EXPECT_GT(system.totalRevenue(), 0);
    EXPECT_FALSE(system.revenueByMovie().empty());
    EXPECT_FALSE(system.revenueByDate().empty());
}

TEST(PersistenceTest, SaveLoadPreservesCoreCounts) {
    CinemaSystem original;
    original.loadSampleData();
    original.saveData("test_data");

    CinemaSystem loaded;
    loaded.loadData("test_data");

    EXPECT_EQ(loaded.movies().size(), original.movies().size());
    EXPECT_EQ(loaded.rooms().size(), original.rooms().size());
    EXPECT_EQ(loaded.tickets().size(), original.tickets().size());
}
