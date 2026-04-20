#include "application/StorageService.h"
#include <filesystem>

std::vector<RestorePoint> StorageService::getRestorePoints(const std::filesystem::path& jobPath) {
    std::vector<RestorePoint> points;

    if (!std::filesystem::exists(jobPath))
        return points;

    for (auto& entry : std::filesystem::directory_iterator(jobPath)) {
        if (entry.is_directory()) {
            points.emplace_back(
                entry.path().filename().string(),
                entry.path(),
                std::chrono::system_clock::now(),
                BackupType::FULL
                );
        }
    }

    return points;
}
