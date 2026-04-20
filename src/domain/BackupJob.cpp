#include "domain/BackupJob.h"

BackupJob::BackupJob(const std::string& id,
                     const std::string& name,
                     const std::filesystem::path& source,
                     const std::filesystem::path& target,
                     const Schedule& schedule,
                     const RetentionPolicy& retention)
    : id(id),
    name(name),
    source(source),
    target(target),
    schedule(schedule),
    enabled(true),
    retention(retention) {}

std::string BackupJob::getId() const {
    return id;
}

std::string BackupJob::getName() const {
    return name;
}

std::filesystem::path BackupJob::getSource() const {
    return source;
}

std::filesystem::path BackupJob::getTarget() const {
    return target;
}

Schedule& BackupJob::getSchedule() {
    return schedule;
}

RetentionPolicy& BackupJob::getRetention() {
    return retention;
}

bool BackupJob::isEnabled() const {
    return enabled;
}

void BackupJob::enable() {
    enabled = true;
}

void BackupJob::disable() {
    enabled = false;
}
