cmake_minimum_required(VERSION 3.16)
project(HotelBookingSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(hotel
    src/main.cpp
    src/app.cpp
    src/models/room.cpp
    src/models/customer.cpp
    src/models/booking.cpp
    src/models/invoice.cpp
    src/modules/room_manager.cpp
    src/modules/booking_manager.cpp
    src/modules/report_manager.cpp
    src/modules/export_manager.cpp
    src/utils/validation.cpp
    src/utils/file_handler.cpp
    src/utils/date_time.cpp
    src/utils/ui.cpp
)
target_include_directories(hotel PRIVATE include)
