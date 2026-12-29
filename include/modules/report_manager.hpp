#pragma once
#include "modules/booking_manager.hpp"
#include "modules/room_manager.hpp"
#include "modules/export_manager.hpp"
#include <string>

class ReportManager {
    BookingManager& bookingMgr;
    RoomManager& roomMgr;
    std::string exportDir;
public:
    ReportManager(BookingManager& b, RoomManager& r, std::string exportDir);

    void dashboard();
    void dailyReport();
    void exportMenu();
};