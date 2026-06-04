# CinemaManagement

Console C++17 project for a mini cinema management system. The project is structured with OOP classes, separated headers/sources, sample data, JSON persistence, a complete console menu, and test executables.

## Build

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Run

```bash
./CinemaManagement
```

Run GoogleTest tests:

```bash
./google_tests
```

Run simple assert-based demo tests:

```bash
./basic_tests
```

## Implemented Features

- Movie management: add, update, stop showing, search by name, filter by genre, list showing movies.
- Room management: add, update, list rooms, check room existence, display seat map.
- Showtime management: add showtime, list by date, list by movie, list all, show booked seat map.
- Customer management: add customer, find by phone, ticket history, total spending.
- Ticket management: sell ticket, view sold tickets.
- Showtime conflict checking with 15 minutes cleanup time.
- Ticket selling with seat validation and age restriction.
- Ticket pricing polymorphism: adult, child, student.
- Discount polymorphism: percentage, fixed amount, membership.
- Revenue reports: total tickets, total revenue, revenue by movie, revenue by date, top 3 movies, occupancy rate.
- Save/load JSON files in `data/` using `nlohmann/json`.
- Sample data with 5 movies, 3 rooms, 6 showtimes, 10 customers, 20 tickets, and 3 discount codes.
- Demo tests and GoogleTest tests for the required validation cases.

## Notes

- GoogleTest is provided through CMake FetchContent, so the first configure/build needs internet access to download dependencies.

## Class Diagram

![Class diagram](docs/class_diagram.png)

## OOP Principles Used

- Encapsulation: class fields are private and exposed through focused methods.
- Inheritance: pricing and discount classes inherit from abstract base classes.
- Polymorphism: `TicketPricingStrategy` and `DiscountPolicy` are used through virtual methods.
- Composition: `CinemaSystem` owns collections of movies, rooms, showtimes, customers, tickets, and discount policies.

## Data Storage

Data is saved as JSON files using `nlohmann/json`:

- `data/movies.json`
- `data/rooms.json`
- `data/customers.json`
- `data/showtimes.json`
- `data/tickets.json`

Example movie row:

```json
{
    "id": "M001",
    "title": "Dune 2",
    "genre": "Sci-fi",
    "durationMinutes": 166,
    "ageRestriction": 13,
    "status": "Showing"
}
```

## Sample Log

```text
========== CINEMA MANAGEMENT ==========
1. Movie management
2. Room management
3. Showtime management
4. Customer management
5. Sell ticket
6. View tickets
7. Revenue report
8. Save data
9. Load data
0. Exit
=======================================
```

Example test log:

```text
[  PASSED  ] 17 tests.
```
