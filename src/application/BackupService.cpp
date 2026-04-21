#include "application/BackupService.h"
#include <filesystem>

namespace fs = std::filesystem;

void BackupService::runBackup(BackupJob& job) {

    auto files = fileService.listFiles(job.getSource());

    bool isFirst = job.getRestorePoints().empty();

    std::vector<fs::path> toCopy;

    if (isFirst) {
        toCopy = files; // FULL
    } else {
        auto changed = diffService.getChangedFiles(files);
        toCopy = changed; // INCREMENTAL
    }

    fs::path backupDir = job.getTarget() / std::to_string(std::time(nullptr));
    fs::create_directories(backupDir);

    for (auto& file : toCopy) {
        fs::path dest = backupDir / fs::relative(file, job.getSource());
        fileService.copyFile(file, dest);
    }

    compressionService.compress(backupDir);

    RestorePoint point(
        std::to_string(std::time(nullptr)),
        backupDir,
        std::chrono::system_clock::now(),
        isFirst ? BackupType::FULL : BackupType::INCREMENTAL
        );

    job.addRestorePoint(point);

    retentionService.applyRetention(job);

    job.getSchedule().updateLastRun(std::chrono::system_clock::now());
}
