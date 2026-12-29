#pragma once
#include <string>

class Booking {
public:
    std::string bookingId;
    std::string customerId;
    std::string customerName;
    std::string roomId;
    std::string roomType;
    std::string checkIn;
    std::string checkOut;
    int nights = 0;
    double totalPrice = 0.0;
    bool active = true;

    Booking() = default;
    Booking(std::string bId, std::string cId, std::string cName,
            std::string rId, std::string rType,
            std::string in, std::string out, int nights, double total);

    std::string toCSV() const;
    static Booking fromCSV(const std::string& line);
    void display() const;
};