#include "infrastructure/RetentionService.h"

void RetentionService::applyRetention(BackupJob& job) {

    auto& points = job.getRestorePoints();
    auto& policy = job.getRetention();

    if (points.size() <= policy.getMinRestorePoints())
        return;

    while (points.size() > policy.getMinRestorePoints()) {
        points.erase(points.begin());
    }
}
