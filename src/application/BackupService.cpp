#include "application/BackupService.h"
#include "domain/RestorePoint.h"

#include <filesystem>

void BackupService::runBackup(BackupJob& job) {

    auto files = fileService.listFiles(job.getSource());

    std::vector<std::filesystem::path> changed;

    if (job.getRestorePoints().empty()) {
        changed = files; // полный бэкап
    } else {
        changed = diffService.getChangedFiles(files); // инкрементальный
    }

    std::filesystem::path restorePath =
        job.getTarget() / ("backup_" + std::to_string(std::time(nullptr)));

    std::filesystem::create_directories(restorePath);

    for (auto& file : changed) {
        auto dest = restorePath / file.filename();
        fileService.copyFile(file, dest);
    }

    // сжатие
    compressionService.compress(restorePath);

    // создаём restore point
    RestorePoint point(
        std::to_string(std::time(nullptr)),
        restorePath,
        job.getRestorePoints().empty() ? BackupType::FULL : BackupType::INCREMENTAL
        );

    job.addRestorePoint(point);

    // retention policy
    retentionService.applyRetention(job);

    job.getSchedule().updateLastRun(std::chrono::system_clock::now());
}
