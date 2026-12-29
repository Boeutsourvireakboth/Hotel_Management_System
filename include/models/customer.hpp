#pragma once
#include <string>

class Customer {
public:
    std::string id;
    std::string name;
    std::string phone;

    Customer() = default;
    Customer(std::string id, std::string name, std::string phone);

    std::string toCSV() const;
    static Customer fromCSV(const std::string& line);
    void display() const;
};