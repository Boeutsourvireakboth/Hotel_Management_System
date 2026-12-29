#pragma once
#include <string>

namespace validation {

bool isValidRoomId(const std::string& s);
bool isValidType(const std::string& s);     // Single, Double, Suite
bool isValidDate(const std::string& s);     // DD-MM-YYYY
bool isValidPhone(const std::string& s);
bool isValidName(const std::string& s);

} // namespace validation