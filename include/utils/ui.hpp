#pragma once
#include <string>

#ifdef _WIN32
  #include <windows.h>
  #define ENABLE_COLORS 1
#endif

namespace ui {

enum class Color { Default, Red, Green, Yellow, Cyan, Magenta, Bold };

void setColor(Color c);
void resetColor();

void line(char c = '=', int len = 60);
void header(const std::string& title);
void success(const std::string& msg);
void warning(const std::string& msg);
void error(const std::string& msg);
void info(const std::string& msg);
void pause();

bool confirm(const std::string& question);

// Safe integer input with fail-state recovery and bounds
int readInt(const std::string& prompt, int minVal, int maxVal);
double readDouble(const std::string& prompt, double minVal, double maxVal);
std::string readLine(const std::string& prompt);
std::string readLineRequired(const std::string& prompt);

} // namespace ui