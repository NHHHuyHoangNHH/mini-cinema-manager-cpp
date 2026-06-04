cmake_minimum_required(VERSION 3.16)
project(CinemaManagement LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(cinema_core
    src/Movie.cpp
    src/Room.cpp
    src/Seat.cpp
    src/Showtime.cpp
    src/Customer.cpp
    src/Ticket.cpp
    src/TicketPricingStrategy.cpp
    src/DiscountPolicy.cpp
    src/CinemaSystem.cpp
)

target_include_directories(cinema_core PUBLIC include)

add_executable(CinemaManagement src/main.cpp)
target_link_libraries(CinemaManagement PRIVATE cinema_core)

add_executable(basic_tests tests/basic_tests.cpp)
target_link_libraries(basic_tests PRIVATE cinema_core)

include(FetchContent)

FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)

FetchContent_MakeAvailable(nlohmann_json)

target_link_libraries(cinema_core PUBLIC nlohmann_json::nlohmann_json)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(google_tests
    tests/google_tests.cpp
)

target_link_libraries(google_tests
    PRIVATE
    cinema_core
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(google_tests)