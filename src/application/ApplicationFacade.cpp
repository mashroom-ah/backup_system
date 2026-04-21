#include "application/ApplicationFacade.h"

ApplicationFacade::ApplicationFacade() {
    jobService.load();
}

void ApplicationFacade::createJob(const BackupJob& job) {
    jobService.createJob(job);
}

void ApplicationFacade::deleteJob(const std::string& id) {
    jobService.deleteJob(id);
}

void ApplicationFacade::runBackup(const std::string& id) {
    for (auto& job : jobService.getJobs()) {
        if (job.getId() == id) {
            backupService.runBackup(job);
            return;
        }
    }
}

void ApplicationFacade::restore(const std::string& jobId, const std::string& pointId) {
    for (auto& job : jobService.getJobs()) {
        if (job.getId() == jobId) {
            restoreService.restore(job, pointId);
            return;
        }
    }
}

std::vector<BackupJob>& ApplicationFacade::getJobs() {
    return jobService.getJobs();
}
