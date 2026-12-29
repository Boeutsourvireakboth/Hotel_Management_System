#include "modules/booking_manager.hpp"
#include "models/invoice.hpp"
#include "utils/ui.hpp"
#include "utils/file_handler.hpp"
#include "utils/validation.hpp"
#include "utils/date_time.hpp"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <set>

BookingManager::BookingManager(std::string bookingsPath, std::string customersPath,
                               std::string invoiceHistoryPath, std::string auditPath,
                               RoomManager& rooms)
    : bookingsPath(std::move(bookingsPath)),
      customersPath(std::move(customersPath)),
      invoiceHistoryPath(std::move(invoiceHistoryPath)),
      auditPath(std::move(auditPath)),
      roomMgr(rooms) {
    load();
}

void BookingManager::load() {
    bookings.clear();
    customers.clear();
    for (const auto& l : fh::readLines(bookingsPath))
        if (!l.empty()) bookings.push_back(Booking::fromCSV(l));
    for (const auto& l : fh::readLines(customersPath))
        if (!l.empty()) customers.push_back(Customer::fromCSV(l));
}

bool BookingManager::saveBookings() {
    std::vector<std::string> lines;
    for (const auto& b : bookings) lines.push_back(b.toCSV());
    return fh::writeLines(bookingsPath, lines);
}

bool BookingManager::saveCustomers() {
    std::vector<std::string> lines;
    for (const auto& c : customers) lines.push_back(c.toCSV());
    return fh::writeLines(customersPath, lines);
}

std::string BookingManager::nextBookingId() const {
    std::set<std::string> used;
    for (const auto& b : bookings) used.insert(b.bookingId);
    int n = 1;
    while (used.count("BK" + std::to_string(n))) ++n;
    return "BK" + std::to_string(n);
}

std::string BookingManager::nextCustomerId() const {
    std::set<std::string> used;
    for (const auto& c : customers) used.insert(c.id);
    int n = 1;
    while (used.count("C" + std::to_string(n))) ++n;
    return "C" + std::to_string(n);
}

Booking* BookingManager::findAny(const std::string& id) {
    for (auto& b : bookings) if (b.bookingId == id) return &b;
    return nullptr;
}

void BookingManager::logActivity(const std::string& action) {
    fh::appendLine(auditPath, dt::nowDateTime() + " | " + action);
}

void BookingManager::listAll() {
    ui::header("ALL BOOKINGS");
    if (bookings.empty()) { ui::info("No bookings yet."); ui::pause(); return; }
    std::cout << std::left << std::setw(8) << "ID" << std::setw(16) << "Customer"
              << std::setw(8) << "Room" << std::setw(8) << "Type"
              << std::setw(12) << "Check-in" << std::setw(12) << "Check-out"
              << std::setw(6) << "Nights" << std::setw(10) << "Total" << "Status\n";
    ui::line('-');
    for (const auto& b : bookings) b.display();
    ui::pause();
}

void BookingManager::makeBooking() {
    ui::header("BOOK A ROOM");

    std::vector<Room*> avail;
    for (auto& r : roomMgr.all()) if (r.isAvailable) avail.push_back(&r);
    if (avail.empty()) { ui::warning("No rooms available."); ui::pause(); return; }

    std::cout << std::left << std::setw(10) << "ID" << std::setw(12) << "Type"
              << std::setw(12) << "Price" << "Status\n";
    ui::line('-');
    for (auto* r : avail) r->display();

    std::string rid = ui::readLineRequired("\nEnter Room ID: ");
    Room* room = roomMgr.find(rid);
    if (!room || !room->isAvailable) { ui::error("Room not available."); ui::pause(); return; }

    Customer c;
    c.id = nextCustomerId();
    c.name = ui::readLineRequired("Customer Name: ");
    if (!validation::isValidName(c.name)) { ui::error("Invalid name."); return; }
    c.phone = ui::readLineRequired("Phone: ");
    if (!validation::isValidPhone(c.phone)) { ui::error("Invalid phone."); return; }

    std::string in  = ui::readLineRequired("Check-in (DD-MM-YYYY): ");
    std::string out = ui::readLineRequired("Check-out (DD-MM-YYYY): ");
    if (!validation::isValidDate(in) || !validation::isValidDate(out)) {
        ui::error("Invalid date format."); return;
    }
    int nights = ui::readInt("Number of nights: ", 1, 365);

    double total = room->price * nights;
    Booking b(nextBookingId(), c.id, c.name, room->id, room->type, in, out, nights, total);
    bookings.push_back(b);
    customers.push_back(c);
    room->isAvailable = false;

    if (!saveBookings() || !saveCustomers() || !roomMgr.save())
        ui::warning("Some data failed to save.");

    logActivity("BOOKING CREATED: " + b.bookingId + " for " + c.name + " in " + room->id);
    ui::success("Booking confirmed: " + b.bookingId);
    Invoice::print(b, invoiceHistoryPath);
    ui::pause();
}

void BookingManager::viewInvoices() {
    ui::header("PRINT INVOICE");
    std::string id = ui::readLineRequired("Booking ID: ");
    Booking* b = findAny(id);
    if (!b) { ui::error("Booking not found."); ui::pause(); return; }
    Invoice::print(*b, invoiceHistoryPath);
    ui::pause();
}

void BookingManager::checkInOut() {
    ui::header("CHECK-OUT / ROOM STATUS");
    std::string id = ui::readLineRequired("Booking ID to check-out: ");
    Booking* b = findAny(id);
    if (!b || !b->active) { ui::error("Active booking not found."); ui::pause(); return; }
    b->active = false;
    if (auto* r = roomMgr.find(b->roomId)) r->isAvailable = true;
    saveBookings(); roomMgr.save();
    logActivity("CHECK-OUT: " + b->bookingId);
    ui::success("Checked out. Room " + b->roomId + " is now available.");
    ui::pause();
}

void BookingManager::cancelBooking() {
    ui::header("CANCEL BOOKING");
    std::string id = ui::readLineRequired("Booking ID to cancel: ");
    Booking* b = findAny(id);
    if (!b || !b->active) { ui::error("Active booking not found."); ui::pause(); return; }
    if (!ui::confirm("Cancel booking " + id + "?")) { ui::info("Cancelled."); ui::pause(); return; }
    b->active = false;
    if (auto* r = roomMgr.find(b->roomId)) r->isAvailable = true;
    saveBookings(); roomMgr.save();
    logActivity("BOOKING CANCELLED: " + b->bookingId);
    ui::success("Booking cancelled.");
    ui::pause();
}

void BookingManager::searchAndFilter() {
    ui::header("SEARCH / FILTER BOOKINGS");
    std::cout << "1. Search by customer name\n"
              << "2. Search by booking ID\n"
              << "3. Filter by room type\n"
              << "4. Filter active bookings only\n"
              << "0. Back\n";
    int c = ui::readInt("Choose: ", 0, 4);
    if (c == 0) return;

    std::vector<const Booking*> results;
    if (c == 1) {
        std::string q = ui::readLineRequired("Name contains: ");
        std::string lq = q;
        std::transform(lq.begin(), lq.end(), lq.begin(), ::tolower);
        for (const auto& b : bookings) {
            std::string ln = b.customerName;
            std::transform(ln.begin(), ln.end(), ln.begin(), ::tolower);
            if (ln.find(lq) != std::string::npos) results.push_back(&b);
        }
    } else if (c == 2) {
        std::string q = ui::readLineRequired("Booking ID: ");
        for (const auto& b : bookings) if (b.bookingId == q) results.push_back(&b);
    } else if (c == 3) {
        std::string t = ui::readLineRequired("Room type (Single/Double/Suite): ");
        if (!validation::isValidType(t)) { ui::error("Invalid type."); return; }
        for (const auto& b : bookings) if (b.roomType == t) results.push_back(&b);
    } else {
        for (const auto& b : bookings) if (b.active) results.push_back(&b);
    }

    if (results.empty()) { ui::info("No matching bookings."); ui::pause(); return; }
    std::cout << "\n" << std::left << std::setw(8) << "ID" << std::setw(16) << "Customer"
              << std::setw(8) << "Room" << std::setw(8) << "Type"
              << std::setw(12) << "Check-in" << std::setw(12) << "Check-out"
              << std::setw(6) << "Nights" << std::setw(10) << "Total" << "Status\n";
    ui::line('-');
    for (auto* b : results) b->display();
    ui::pause();
}