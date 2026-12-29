#include "utils/file_handler.hpp"
#include "utils/date_time.hpp"
#include "utils/ui.hpp"
#include <fstream>
#include <filesystem>

namespace fs = std::filesystem;

namespace fh {

std::vector<std::string> readLines(const std::string& path) {
    std::vector<std::string> out;
    std::ifstream f(path);
    if (!f) return out;
    std::string line;
    while (std::getline(f, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        out.push_back(line);
    }
    return out;
}

bool writeLines(const std::string& path, const std::vector<std::string>& lines) {
    std::ofstream f(path, std::ios::trunc);
    if (!f) return false;
    for (const auto& l : lines) f << l << "\n";
    return true;
}

bool appendLine(const std::string& path, const std::string& line) {
    std::ofstream f(path, std::ios::app);
    if (!f) return false;
    f << line << "\n";
    return true;
}

bool exists(const std::string& path) {
    return fs::exists(path);
}

bool ensureDir(const std::string& dir) {
    std::error_code ec;
    fs::create_directories(dir, ec);
    return !ec;
}

bool backupAll(const std::string& dataDir, const std::string& backupsDir) {
    if (!ensureDir(backupsDir)) return false;
    std::string stamp = "backup_" + dt::timestampForFile();
    fs::path dest = fs::path(backupsDir) / stamp;
    std::error_code ec;
    fs::create_directories(dest, ec);
    if (ec) return false;
    bool any = false;
    for (auto& entry : fs::directory_iterator(dataDir, ec)) {
        if (entry.is_regular_file()) {
            fs::copy_file(entry.path(), dest / entry.path().filename(),
                          fs::copy_options::overwrite_existing, ec);
            any = true;
        }
    }
    return any;
}

} // namespace fh