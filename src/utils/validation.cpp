#include "utils/validation.hpp"
#include <algorithm>
#include <cctype>

namespace validation {

bool isValidRoomId(const std::string& s) {
    if (s.empty()) return false;
    for (char c : s) if (!std::isalnum(static_cast<unsigned char>(c))) return false;
    return true;
}

bool isValidType(const std::string& s) {
    return s == "Single" || s == "Double" || s == "Suite";
}

bool isValidDate(const std::string& s) {
    // DD-MM-YYYY
    if (s.size() != 10) return false;
    if (s[2] != '-' || s[5] != '-') return false;
    for (int i : {0,1,3,4,6,7,8,9})
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) return false;
    int d = std::stoi(s.substr(0,2));
    int m = std::stoi(s.substr(3,2));
    int y = std::stoi(s.substr(6,4));
    if (m < 1 || m > 12) return false;
    if (d < 1 || d > 31) return false;
    if (y < 1900 || y > 2100) return false;
    return true;
}

bool isValidPhone(const std::string& s) {
    if (s.size() < 6 || s.size() > 20) return false;
    for (char c : s)
        if (!std::isdigit(static_cast<unsigned char>(c)) && c != '+' && c != '-' && c != ' ')
            return false;
    return true;
}

bool isValidName(const std::string& s) {
    if (s.empty() || s.size() > 80) return false;
    return true;
}

} // namespace validation