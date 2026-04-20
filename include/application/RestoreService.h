#pragma once

#include "domain/BackupJob.h"
#include "domain/RestorePoint.h"

class RestoreService {
public:
    void restore(BackupJob& job, const RestorePoint& point);
};
