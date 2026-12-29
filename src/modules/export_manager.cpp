#include "modules/export_manager.hpp"
#include "utils/date_time.hpp"
#include "utils/file_handler.hpp"
#include "utils/ui.hpp"
#include <fstream>
#include <sstream>

#ifdef USE_XLSXWRITER
  #include <xlsxwriter.h>
#endif

namespace {
std::string csvEscape(const std::string& s) {
    if (s.find_first_of(",\"\n") == std::string::npos) return s;
    std::string out = "\"";
    for (char c : s) { if (c == '"') out += '"'; out += c; }
    out += "\"";
    return out;
}
}

std::string ExportManager::writeCSV(const std::string& baseDir,
                                    const std::string& prefix,
                                    const std::vector<std::string>& headers,
                                    const std::vector<std::vector<std::string>>& rows) {
    fh::ensureDir(baseDir);
    std::string path = baseDir + "/" + prefix + "_" + dt::timestampForFile() + ".csv";
    std::ofstream f(path);
    if (!f) return "";
    // UTF-8 BOM for Excel-friendly opening
    f << "\xEF\xBB\xBF";
    for (size_t i = 0; i < headers.size(); ++i) {
        f << csvEscape(headers[i]);
        if (i + 1 < headers.size()) f << ",";
    }
    f << "\n";
    for (const auto& r : rows) {
        for (size_t i = 0; i < r.size(); ++i) {
            f << csvEscape(r[i]);
            if (i + 1 < r.size()) f << ",";
        }
        f << "\n";
    }
    return path;
}

std::string ExportManager::writeExcelOrCSV(const std::string& baseDir,
                                           const std::string& prefix,
                                           const std::vector<std::string>& headers,
                                           const std::vector<std::vector<std::string>>& rows) {
#ifdef USE_XLSXWRITER
    fh::ensureDir(baseDir);
    std::string path = baseDir + "/" + prefix + "_" + dt::timestampForFile() + ".xlsx";
    lxw_workbook  *wb  = workbook_new(path.c_str());
    lxw_worksheet *ws  = workbook_add_worksheet(wb, prefix.c_str());
    for (size_t c = 0; c < headers.size(); ++c)
        worksheet_write_string(ws, 0, static_cast<lxw_col_t>(c), headers[c].c_str(), nullptr);
    for (size_t r = 0; r < rows.size(); ++r)
        for (size_t c = 0; c < rows[r].size(); ++c)
            worksheet_write_string(ws, static_cast<lxw_row_t>(r + 1),
                                   static_cast<lxw_col_t>(c), rows[r][c].c_str(), nullptr);
    workbook_close(wb);
    return path;
#else
    return writeCSV(baseDir, prefix, headers, rows);
#endif
}