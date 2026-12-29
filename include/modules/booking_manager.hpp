#pragma once
#include "models/booking.hpp"
#include "models/customer.hpp"
#include "modules/room_manager.hpp"
#include <vector>
#include <string>

class BookingManager {
    std::vector<Booking> bookings;
    std::vector<Customer> customers;
    std::string bookingsPath;
    std::string customersPath;
    std::string invoiceHistoryPath;
    std::string auditPath;
    RoomManager& roomMgr;

    std::string nextBookingId() const;
    std::string nextCustomerId() const;
    Booking* findAny(const std::string& id);
    void logActivity(const std::string& action);

public:
    BookingManager(std::string bookingsPath, std::string customersPath,
                   std::string invoiceHistoryPath, std::string auditPath,
                   RoomManager& rooms);
    void load();
    bool saveBookings();
    bool saveCustomers();

    const std::vector<Booking>& allBookings() const { return bookings; }
    const std::vector<Customer>& allCustomers() const { return customers; }

    void makeBooking();
    void viewInvoices();
    void checkInOut();
    void searchAndFilter();
    void cancelBooking();
    void listAll();

    // For reports
    const std::string& auditFile() const { return auditPath; }
    const std::string& invoiceFile() const { return invoiceHistoryPath; }
};