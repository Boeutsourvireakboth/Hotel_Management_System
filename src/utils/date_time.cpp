#include "utils/date_time.hpp"
#include <ctime>
#include <cstdio>

namespace dt {

std::string nowDate() {
    time_t t = time(nullptr);
    tm* l = localtime(&t);
    char b[20];
    std::snprintf(b, sizeof(b), "%02d-%02d-%04d", l->tm_mday, l->tm_mon + 1, l->tm_year + 1900);
    return b;
}

std::string nowDateTime() {
    time_t t = time(nullptr);
    tm* l = localtime(&t);
    char b[32];
    std::snprintf(b, sizeof(b), "%02d-%02d-%04d %02d:%02d:%02d",
                  l->tm_mday, l->tm_mon + 1, l->tm_year + 1900,
                  l->tm_hour, l->tm_min, l->tm_sec);
    return b;
}

std::string timestampForFile() {
    time_t t = time(nullptr);
    tm* l = localtime(&t);
    char b[32];
    std::snprintf(b, sizeof(b), "%04d%02d%02d_%02d%02d%02d",
                  l->tm_year + 1900, l->tm_mon + 1, l->tm_mday,
                  l->tm_hour, l->tm_min, l->tm_sec);
    return b;
}

} // namespace dt