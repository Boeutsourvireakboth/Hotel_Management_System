#include "utils/file_handler.hpp"
#include "modules/report_manager.hpp"
#include "utils/ui.hpp"
#include "utils/date_time.hpp"
#include <iostream>
#include <iomanip>
#include <map>

ReportManager::ReportManager(BookingManager& b, RoomManager& r, std::string dir)
    : bookingMgr(b), roomMgr(r), exportDir(std::move(dir)) {}

void ReportManager::dashboard() {
    const auto& bookings = bookingMgr.allBookings();
    int active = 0;
    double revenue = 0.0;
    for (const auto& b : bookings) {
        if (b.active) ++active;
        revenue += b.totalPrice;
    }
    double revWithTax = revenue * 1.10;

    ui::header("DASHBOARD");
    std::cout << "Date                : " << dt::nowDate() << "\n"
              << "Total Rooms         : " << roomMgr.all().size() << "\n"
              << "Available Rooms     : " << roomMgr.availableCount() << "\n"
              << "Total Bookings      : " << bookings.size() << "\n"
              << "Active Bookings     : " << active << "\n"
              << "Gross Revenue       : $" << std::fixed << std::setprecision(2) << revenue << "\n"
              << "Revenue (incl. tax) : $" << revWithTax << "\n";
    ui::line();
}

void ReportManager::dailyReport() {
    const auto& bookings = bookingMgr.allBookings();
    double revenue = 0.0;
    int total = 0;
    std::map<std::string, int> typeCount;

    for (const auto& b : bookings) {
        if (!b.active) continue;              // only active bookings count
        revenue += b.totalPrice * 1.10;
        ++total;
        typeCount[b.roomType]++;
    }
    std::string best; int bestN = 0;
    for (const auto& p : typeCount)
        if (p.second > bestN) { bestN = p.second; best = p.first; }

    ui::header("DAILY / ACTIVE REPORT");
    std::cout << "Date            : " << dt::nowDate() << "\n"
              << "Active Bookings : " << total << "\n"
              << "Revenue (tax)   : $" << std::fixed << std::setprecision(2) << revenue << "\n"
              << "Best Room Type  : " << (best.empty() ? "N/A" : best) << "\n"
              << "Rooms Available : " << roomMgr.availableCount() << "/" << roomMgr.all().size() << "\n";
    ui::line();

    std::cout << "\nRecent Activity:\n";
    auto audit = fh::readLines(bookingMgr.auditFile());
    size_t start = audit.size() > 10 ? audit.size() - 10 : 0;
    for (size_t i = start; i < audit.size(); ++i) std::cout << "  " << audit[i] << "\n";
    ui::pause();
}

void ReportManager::exportMenu() {
    ui::header("EXPORT DATA");
    std::cout << "1. Rooms (Excel/CSV)\n"
              << "2. All Bookings (Excel/CSV)\n"
              << "3. Active Bookings only (Excel/CSV)\n"
              << "4. Revenue Report (Excel/CSV)\n"
              << "0. Back\n";
    int c = ui::readInt("Choose: ", 0, 4);
    if (c == 0) return;

    if (c == 1) {
        std::vector<std::string> headers = {"Room ID","Type","Price","Status"};
        std::vector<std::vector<std::string>> rows;
        for (const auto& r : roomMgr.all())
            rows.push_back({r.id, r.type, std::to_string(r.price),
                            r.isAvailable ? "Available" : "Occupied"});
        if (rows.empty()) { ui::warning("No rooms to export."); ui::pause(); return; }
        auto path = ExportManager::writeExcelOrCSV(exportDir, "rooms", headers, rows);
        if (!path.empty()) ui::success("Exported: " + path);
        else ui::error("Export failed.");
    }
    else if (c == 2 || c == 3) {
        std::vector<std::string> headers = {"Booking ID","Customer","Room","Type",
                                            "Check-in","Check-out","Nights","Total","Status"};
        std::vector<std::vector<std::string>> rows;
        for (const auto& b : bookingMgr.allBookings()) {
            if (c == 3 && !b.active) continue;
            rows.push_back({b.bookingId, b.customerName, b.roomId, b.roomType,
                            b.checkIn, b.checkOut, std::to_string(b.nights),
                            std::to_string(b.totalPrice), b.active ? "Active" : "Closed"});
        }
        if (rows.empty()) { ui::warning("No bookings to export."); ui::pause(); return; }
        auto path = ExportManager::writeExcelOrCSV(exportDir,
                                                   c == 3 ? "active_bookings" : "bookings",
                                                   headers, rows);
        if (!path.empty()) ui::success("Exported: " + path);
        else ui::error("Export failed.");
    }
    else if (c == 4) {
        std::vector<std::string> headers = {"Booking ID","Customer","Room",
                                            "Subtotal","Tax","Grand Total"};
        std::vector<std::vector<std::string>> rows;
        double total = 0.0;
        for (const auto& b : bookingMgr.allBookings()) {
            double tax = b.totalPrice * 0.10;
            double gt  = b.totalPrice + tax;
            rows.push_back({b.bookingId, b.customerName, b.roomId,
                            std::to_string(b.totalPrice),
                            std::to_string(tax),
                            std::to_string(gt)});
            total += gt;
        }
        if (rows.empty()) { ui::warning("No revenue data to export."); ui::pause(); return; }
        rows.push_back({"TOTAL","","","","",std::to_string(total)});
        auto path = ExportManager::writeExcelOrCSV(exportDir, "revenue_report", headers, rows);
        if (!path.empty()) ui::success("Exported: " + path);
        else ui::error("Export failed.");
    }
    ui::pause();
}