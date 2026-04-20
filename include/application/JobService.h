#pragma once

#include <vector>
#include "domain/BackupJob.h"

class JobService {
private:
    std::vector<BackupJob> jobs;

public:
    void load();
    void save();

    void createJob(const BackupJob& job);
    void updateJob(const BackupJob& job);
    void deleteJob(const std::string& id);

    std::vector<BackupJob>& getJobs();
    BackupJob* findById(const std::string& id);
};
