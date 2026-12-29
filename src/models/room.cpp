#include "models/room.hpp"
#include "utils/ui.hpp"
#include <sstream>
#include <iomanip>
#include <iostream>

Room::Room(std::string id, std::string type, double price, bool available)
    : id(std::move(id)), type(std::move(type)), price(price), isAvailable(available) {}

std::string Room::toCSV() const {
    return id + "," + type + "," + std::to_string(price) + "," + (isAvailable ? "1" : "0");
}

Room Room::fromCSV(const std::string& line) {
    std::stringstream ss(line);
    std::string id, type, p, a;
    std::getline(ss, id, ',');
    std::getline(ss, type, ',');
    std::getline(ss, p, ',');
    std::getline(ss, a, ',');
    Room r;
    r.id = id;
    r.type = type;
    try { r.price = std::stod(p); } catch (...) { r.price = 0.0; }
    r.isAvailable = (a == "1");
    return r;
}

void Room::display() const {
    std::cout << std::left << std::setw(10) << id
              << std::setw(12) << type
              << "$" << std::setw(9) << std::fixed << std::setprecision(2) << price
              << std::setw(12) << (isAvailable ? "Available" : "Occupied") << "\n";
}