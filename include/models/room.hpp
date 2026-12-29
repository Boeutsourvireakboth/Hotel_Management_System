#pragma once
#include <string>

class Room {
public:
    std::string id;
    std::string type;      // Single / Double / Suite
    double price = 0.0;
    bool isAvailable = true;

    Room() = default;
    Room(std::string id, std::string type, double price, bool available);

    std::string toCSV() const;
    static Room fromCSV(const std::string& line);
    void display() const;
};