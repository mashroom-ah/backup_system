#include "application/BackupService.h"
#include "infrastructure/FileService.h"
#include "infrastructure/DiffService.h"
#include "infrastructure/CompressionService.h"
#include "infrastructure/RetentionService.h"

#include <chrono>
#include <filesystem>
#include <iostream>

static std::string nowString() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);

    char buf[64];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d_%H-%M-%S", std::localtime(&t));
    return buf;
}

void BackupService::runBackup(BackupJob& job) {
    FileService fileService;
    DiffService diffService;
    CompressionService compression;
    RetentionService retention;

    auto source = job.getSource();
    auto base = job.getTarget() / job.getName();

    std::filesystem::create_directories(base);

    std::string timestamp = nowString();
    auto currentBackup = base / timestamp;

    std::filesystem::create_directories(currentBackup);

    std::vector<std::filesystem::path> files;

    // если это папка
    if (std::filesystem::is_directory(source)) {
        files = fileService.listFiles(source);
    } else {
        files.push_back(source);
    }

    // проверяем предыдущий бэкап
    std::filesystem::path lastBackup;
    for (auto& entry : std::filesystem::directory_iterator(base)) {
        lastBackup = entry.path(); // последний найденный
    }

    bool isFull = !std::filesystem::exists(lastBackup);

    std::vector<std::filesystem::path> toCopy;

    if (isFull) {
        toCopy = files;
    } else {
        toCopy = diffService.getChangedFiles(files, lastBackup);
    }

    for (auto& file : toCopy) {
        auto relative = std::filesystem::relative(file, source);
        auto dest = currentBackup / relative;

        try {
            fileService.copyFile(file, dest);
            compression.compress(dest);
        } catch (...) {
            std::cerr << "Error copying file: " << file << std::endl;
        }
    }

    // обновляем время
    job.getSchedule().updateLastRun(std::chrono::system_clock::now());

    // применяем retention
    retention.applyRetention(job);
}
