#pragma once
#include "modules/room_manager.hpp"
#include "modules/booking_manager.hpp"
#include "modules/report_manager.hpp"

class HotelSystem {
    RoomManager roomMgr;
    BookingManager bookingMgr;
    ReportManager reportMgr;

    void seedDefaults();
public:
    HotelSystem();
    void run();
};