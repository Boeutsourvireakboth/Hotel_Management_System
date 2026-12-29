#pragma once
#include <string>
#include <vector>

namespace fh {

std::vector<std::string> readLines(const std::string& path);
bool writeLines(const std::string& path, const std::vector<std::string>& lines);
bool appendLine(const std::string& path, const std::string& line);
bool exists(const std::string& path);
bool ensureDir(const std::string& dir);

// Backup data/* to backups/<timestamp>/
bool backupAll(const std::string& dataDir, const std::string& backupsDir);

} // namespace fh