#pragma once

#include <vector>
#include "domain/BackupJob.h"

class JobRepository {
public:
    void save(const std::vector<BackupJob>& jobs);
    std::vector<BackupJob> load();
};
