#include "utils/ui.hpp"
#include <iostream>
#include <limits>
#include <algorithm>
#include <cctype>

namespace ui {

void setColor(Color c) {
#ifdef ENABLE_COLORS
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    switch (c) {
        case Color::Red:     SetConsoleTextAttribute(h, 12); break;
        case Color::Green:   SetConsoleTextAttribute(h, 10); break;
        case Color::Yellow:  SetConsoleTextAttribute(h, 14); break;
        case Color::Cyan:    SetConsoleTextAttribute(h, 11); break;
        case Color::Magenta: SetConsoleTextAttribute(h, 13); break;
        case Color::Bold:    SetConsoleTextAttribute(h, 15); break;
        default:             SetConsoleTextAttribute(h, 7);  break;
    }
#else
    (void)c;
#endif
}

void resetColor() { setColor(Color::Default); }

void line(char c, int len) {
    std::cout << std::string(len, c) << "\n";
}

void header(const std::string& title) {
    line();
    int pad = std::max(0, (60 - static_cast<int>(title.size())) / 2);
    setColor(Color::Cyan);
    std::cout << std::string(pad, ' ') << title << "\n";
    resetColor();
    line();
}

void success(const std::string& msg) { setColor(Color::Green);  std::cout << "  [OK] "    << msg << "\n"; resetColor(); }
void warning(const std::string& msg) { setColor(Color::Yellow); std::cout << "  [WARN] "  << msg << "\n"; resetColor(); }
void error  (const std::string& msg) { setColor(Color::Red);    std::cout << "  [ERROR] " << msg << "\n"; resetColor(); }
void info   (const std::string& msg) { setColor(Color::Cyan);   std::cout << "  [INFO] "  << msg << "\n"; resetColor(); }

void pause() {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

bool confirm(const std::string& question) {
    std::cout << question << " (y/N): ";
    std::string s;
    std::getline(std::cin, s);
    if (s.empty()) return false;
    return std::tolower(static_cast<unsigned char>(s[0])) == 'y';
}

int readInt(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        int v;
        if (std::cin >> v) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (v >= minVal && v <= maxVal) return v;
            error("Value must be between " + std::to_string(minVal) + " and " + std::to_string(maxVal));
        } else {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            error("Invalid number. Try again.");
        }
    }
}

double readDouble(const std::string& prompt, double minVal, double maxVal) {
    while (true) {
        std::cout << prompt;
        double v;
        if (std::cin >> v) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (v >= minVal && v <= maxVal) return v;
            error("Value must be between " + std::to_string(minVal) + " and " + std::to_string(maxVal));
        } else {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            error("Invalid number. Try again.");
        }
    }
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

std::string readLineRequired(const std::string& prompt) {
    while (true) {
        std::string s = readLine(prompt);
        // trim
        size_t a = s.find_first_not_of(" \t\r\n");
        if (a == std::string::npos) { error("This field cannot be empty."); continue; }
        size_t b = s.find_last_not_of(" \t\r\n");
        return s.substr(a, b - a + 1);
    }
}

} // namespace ui