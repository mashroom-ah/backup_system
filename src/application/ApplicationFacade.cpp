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
    auto job = jobService.findById(id);
    if (job) {
        backupService.runBackup(*job);
        jobService.save();
    }
}

void ApplicationFacade::restore(const std::string& jobId, const std::string& pointId) {
    auto job = jobService.findById(jobId);
    if (!job) return;

    auto points = storageService.getRestorePoints(job->getTarget() / job->getName());

    for (auto& p : points) {
        if (p.getId() == pointId) {
            restoreService.restore(*job, p);
            break;
        }
    }
}

std::vector<BackupJob>& ApplicationFacade::getJobs() {
    return jobService.getJobs();
}
