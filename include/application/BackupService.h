#pragma once

#include "domain/BackupJob.h"

class BackupService {
public:
    void runBackup(BackupJob& job);
};
