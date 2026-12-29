#pragma once
#include <string>
#include <vector>

class ExportManager {
public:
    struct Column { std::string header; };

    // Writes rows to CSV. Returns path or empty on error.
    static std::string writeCSV(const std::string& baseDir,
                                const std::string& prefix,
                                const std::vector<std::string>& headers,
                                const std::vector<std::vector<std::string>>& rows);

    // Attempts XLSX if compiled with -DUSE_XLSXWRITER; otherwise falls back to CSV
    // and returns the actual path used.
    static std::string writeExcelOrCSV(const std::string& baseDir,
                                       const std::string& prefix,
                                       const std::vector<std::string>& headers,
                                       const std::vector<std::vector<std::string>>& rows);
};