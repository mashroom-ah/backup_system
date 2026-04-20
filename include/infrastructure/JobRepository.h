#pragma once

#include <vector>
#include "domain/BackupJob.h"

class JobRepository {
public:
    static JobRepository& instance();

    void save(const std::vector<BackupJob>& jobs);
    std::vector<BackupJob> load();

private:
    JobRepository() = default;
};
