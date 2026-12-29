#include "app.hpp"
#include "utils/ui.hpp"
#include "utils/file_handler.hpp"
#include <iostream>

HotelSystem::HotelSystem()
    : roomMgr("data/rooms.csv"),
      bookingMgr("data/bookings.csv", "data/customers.csv",
                 "data/invoice_history.txt", "data/audit.log",
                 roomMgr),
      reportMgr(bookingMgr, roomMgr, "exports") {
    fh::ensureDir("data");
    fh::ensureDir("exports");
    fh::ensureDir("backups");
    seedDefaults();
}

void HotelSystem::seedDefaults() {
    if (!roomMgr.all().empty()) return;
    roomMgr.add(Room("R101", "Single",  45.00, true));
    roomMgr.add(Room("R102", "Single",  45.00, true));
    roomMgr.add(Room("R201", "Double",  75.00, true));
    roomMgr.add(Room("R202", "Double",  75.00, true));
    roomMgr.add(Room("R301", "Suite",  150.00, true));
}

void HotelSystem::run() {
    int c;
    do {
        reportMgr.dashboard();
        std::cout << "1. Room Management\n"
                  << "2. Book a Room\n"
                  << "3. All Bookings\n"
                  << "4. Print Invoice\n"
                  << "5. Check-out\n"
                  << "6. Cancel Booking\n"
                  << "7. Search / Filter Bookings\n"
                  << "8. Export to Excel/CSV\n"
                  << "9. Daily Report & Recent Activity\n"
                  << "10. Backup Data\n"
                  << "0. Exit\n";
        ui::line('-');
        c = ui::readInt("Choose: ", 0, 10);

        switch (c) {
            case 1: roomMgr.menu(); break;
            case 2: bookingMgr.makeBooking(); break;
            case 3: bookingMgr.listAll(); break;
            case 4: bookingMgr.viewInvoices(); break;
            case 5: bookingMgr.checkInOut(); break;
            case 6: bookingMgr.cancelBooking(); break;
            case 7: bookingMgr.searchAndFilter(); break;
            case 8: reportMgr.exportMenu(); break;
            case 9: reportMgr.dailyReport(); break;
            case 10:
                if (fh::backupAll("data", "backups"))
                    ui::success("Backup created in backups/.");
                else
                    ui::error("Backup failed.");
                ui::pause();
                break;
            case 0: ui::info("Goodbye!"); break;
            default: ui::error("Invalid choice.");
        }
    } while (c != 0);
}