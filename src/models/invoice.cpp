#include "models/invoice.hpp"
#include "utils/ui.hpp"
#include <iostream>
#include <iomanip>
#include <fstream>

double Invoice::tax(const Booking& b)        { return b.totalPrice * TAX_RATE; }
double Invoice::grandTotal(const Booking& b) { return b.totalPrice + tax(b); }

void Invoice::print(const Booking& b, const std::string& historyPath) {
    double t = tax(b);
    double g = grandTotal(b);

    // Persist history
    std::ofstream inv(historyPath, std::ios::app);
    if (inv) {
        inv << "=== INVOICE " << b.bookingId << " ===\n"
            << "Customer: " << b.customerName << "\n"
            << "Room: " << b.roomId << " (" << b.roomType << ")\n"
            << "Check-in: " << b.checkIn << " | Check-out: " << b.checkOut << "\n"
            << "Nights: " << b.nights << "\n"
            << "Subtotal: $" << std::fixed << std::setprecision(2) << b.totalPrice << "\n"
            << "Tax (10%): $" << t << "\n"
            << "TOTAL: $" << g << "\n\n";
    }

    ui::line();
    ui::setColor(ui::Color::Cyan);
    std::cout << std::setw(38) << "SUNRISE HOTEL\n";
    ui::resetColor();
    ui::line();
    std::cout << "Booking ID : " << b.bookingId << "\n"
              << "Customer   : " << b.customerName << "\n"
              << "Room       : " << b.roomId << " (" << b.roomType << ")\n"
              << "Check-in   : " << b.checkIn << "\n"
              << "Check-out  : " << b.checkOut << "\n"
              << "Nights     : " << b.nights << "\n";
    ui::line('-');
    std::cout << "Subtotal   : $" << std::fixed << std::setprecision(2) << b.totalPrice << "\n"
              << "Tax (10%)  : $" << t << "\n"
              << "TOTAL      : $" << g << "\n";
    ui::line();
    std::cout << std::setw(34) << "Thank You!\n";
    ui::line();
}