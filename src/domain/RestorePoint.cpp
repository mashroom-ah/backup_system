#include "domain/RestorePoint.h"
#include <iomanip>
#include <sstream>

RestorePoint::RestorePoint(const std::string& id,
                           const std::filesystem::path& path,
                           BackupType type)
    : id(id), path(path), type(type),
    timestamp(std::chrono::system_clock::now()) {}

std::string RestorePoint::getId() const { return id; }

std::filesystem::path RestorePoint::getPath() const { return path; }

std::chrono::system_clock::time_point RestorePoint::getTimestamp() const {
    return timestamp;
}

std::string RestorePoint::getFormattedTime() const {

    auto t = std::chrono::system_clock::to_time_t(timestamp);

    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif

    std::stringstream ss;
    ss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");

    return ss.str();
}
