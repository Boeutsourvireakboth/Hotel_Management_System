#include "models/booking.hpp"
#include <sstream>
#include <iomanip>
#include <iostream>

Booking::Booking(std::string bId, std::string cId, std::string cName,
                 std::string rId, std::string rType,
                 std::string in, std::string out, int nights, double total)
    : bookingId(std::move(bId)), customerId(std::move(cId)),
      customerName(std::move(cName)), roomId(std::move(rId)),
      roomType(std::move(rType)), checkIn(std::move(in)),
      checkOut(std::move(out)), nights(nights), totalPrice(total), active(true) {}

std::string Booking::toCSV() const {
    return bookingId + "," + customerId + "," + customerName + "," +
           roomId + "," + roomType + "," + checkIn + "," + checkOut + "," +
           std::to_string(nights) + "," + std::to_string(totalPrice) + "," +
           (active ? "1" : "0");
}

Booking Booking::fromCSV(const std::string& line) {
    std::stringstream ss(line);
    Booking b;
    std::string n, t, a;
    std::getline(ss, b.bookingId, ',');
    std::getline(ss, b.customerId, ',');
    std::getline(ss, b.customerName, ',');
    std::getline(ss, b.roomId, ',');
    std::getline(ss, b.roomType, ',');
    std::getline(ss, b.checkIn, ',');
    std::getline(ss, b.checkOut, ',');
    std::getline(ss, n, ',');
    std::getline(ss, t, ',');
    std::getline(ss, a, ',');
    try { b.nights = std::stoi(n); } catch (...) { b.nights = 0; }
    try { b.totalPrice = std::stod(t); } catch (...) { b.totalPrice = 0.0; }
    b.active = (a == "1");
    return b;
}

void Booking::display() const {
    std::cout << std::left << std::setw(8) << bookingId
              << std::setw(16) << customerName
              << std::setw(8) << roomId
              << std::setw(8) << roomType
              << std::setw(12) << checkIn
              << std::setw(12) << checkOut
              << std::setw(6) << nights
              << "$" << std::setw(9) << std::fixed << std::setprecision(2) << totalPrice
              << (active ? "Active" : "Closed") << "\n";
}