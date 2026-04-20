#include "infrastructure/RetentionService.h"
#include <filesystem>
#include <vector>
#include <algorithm>

void RetentionService::applyRetention(BackupJob& job) {
    auto base = job.getTarget() / job.getName();

    if (!std::filesystem::exists(base))
        return;

    std::vector<std::filesystem::directory_entry> points;

    for (auto& entry : std::filesystem::directory_iterator(base)) {
        points.push_back(entry);
    }

    std::sort(points.begin(), points.end(),
              [](auto& a, auto& b) {
                  return a.last_write_time() < b.last_write_time();
              });

    int minPoints = job.getRetention().getMinRestorePoints();

    while (points.size() > minPoints) {
        std::filesystem::remove_all(points.front());
        points.erase(points.begin());
    }
}
