#include "models/customer.hpp"
#include <sstream>
#include <iomanip>
#include <iostream>

Customer::Customer(std::string id, std::string name, std::string phone)
    : id(std::move(id)), name(std::move(name)), phone(std::move(phone)) {}

std::string Customer::toCSV() const { return id + "," + name + "," + phone; }

Customer Customer::fromCSV(const std::string& line) {
    std::stringstream ss(line);
    Customer c;
    std::getline(ss, c.id, ',');
    std::getline(ss, c.name, ',');
    std::getline(ss, c.phone, ',');
    return c;
}

void Customer::display() const {
    std::cout << std::left << std::setw(8) << id
              << std::setw(28) << name
              << std::setw(18) << phone << "\n";
}