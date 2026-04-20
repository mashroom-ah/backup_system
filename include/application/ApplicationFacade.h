#pragma once

#include <vector>
#include <string>

#include "domain/BackupJob.h"
#include "application/JobService.h"
#include "application/BackupService.h"
#include "application/RestoreService.h"
#include "application/StorageService.h"

class ApplicationFacade {
private:
    JobService jobService;
    BackupService backupService;
    RestoreService restoreService;
    StorageService storageService;

public:
    ApplicationFacade();

    void createJob(const BackupJob& job);
    void deleteJob(const std::string& id);

    void runBackup(const std::string& id);
    void restore(const std::string& jobId, const std::string& pointId);

    std::vector<BackupJob>& getJobs();
};
