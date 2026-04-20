#include "application/RestoreService.h"
#include "infrastructure/FileService.h"

#include <filesystem>
#include <chrono>

static std::string restoreName(const std::string& base) {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);

    char buf[64];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d_%H-%M-%S", std::localtime(&t));

    return base + "_restored_" + buf;
}

void RestoreService::restore(BackupJob& job, const RestorePoint& point) {
    FileService fileService;

    auto source = point.getPath();
    auto target = job.getSource();

    if (std::filesystem::exists(target)) {
        target = target.parent_path() / restoreName(target.filename().string());
    }

    for (auto& entry : std::filesystem::recursive_directory_iterator(source)) {
        if (entry.is_regular_file()) {
            auto relative = std::filesystem::relative(entry.path(), source);
            auto dest = target / relative;

            fileService.copyFile(entry.path(), dest);
        }
    }
}
