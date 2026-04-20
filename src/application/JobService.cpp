#include <algorithm>
#include "application/JobService.h"
#include "infrastructure/JobRepository.h"

void JobService::load() {
    jobs = JobRepository::instance().load();
}

void JobService::save() {
    JobRepository::instance().save(jobs);
}

void JobService::createJob(const BackupJob& job) {
    jobs.push_back(job);
    save();
}

void JobService::updateJob(const BackupJob& job) {
    for (auto& j : jobs) {
        if (j.getId() == job.getId()) {
            j = job;
            break;
        }
    }
    save();
}

void JobService::deleteJob(const std::string& id) {
    jobs.erase(std::remove_if(jobs.begin(), jobs.end(),
                              [&](const BackupJob& j) { return j.getId() == id; }),
               jobs.end());
    save();
}

std::vector<BackupJob>& JobService::getJobs() {
    return jobs;
}

BackupJob* JobService::findById(const std::string& id) {
    for (auto& j : jobs) {
        if (j.getId() == id)
            return &j;
    }
    return nullptr;
}
