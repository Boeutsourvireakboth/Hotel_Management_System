#pragma once
#include "models/booking.hpp"

class Invoice {
public:
    static constexpr double TAX_RATE = 0.10;
    static double tax(const Booking& b);
    static double grandTotal(const Booking& b);

    // Prints to stdout and appends to invoice history file
    static void print(const Booking& b, const std::string& historyPath);
};