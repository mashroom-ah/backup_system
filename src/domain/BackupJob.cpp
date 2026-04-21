#include "domain/BackupJob.h"

BackupJob::BackupJob(const std::string& id,
                     const std::string& name,
                     const std::filesystem::path& source,
                     const std::filesystem::path& target,
                     const Schedule& schedule,
                     const RetentionPolicy& retention)
    : id(id), name(name), source(source), target(target),
    schedule(schedule), enabled(true), retention(retention) {}

std::string BackupJob::getId() const { return id; }
std::string BackupJob::getName() const { return name; }

std::filesystem::path BackupJob::getSource() const { return source; }
std::filesystem::path BackupJob::getTarget() const { return target; }

// Неконстантные версии
Schedule& BackupJob::getSchedule() { return schedule; }
RetentionPolicy& BackupJob::getRetention() { return retention; }
std::vector<RestorePoint>& BackupJob::getRestorePoints() { return restorePoints; }

// Const-версии
const Schedule& BackupJob::getSchedule() const { return schedule; }
const RetentionPolicy& BackupJob::getRetention() const { return retention; }
const std::vector<RestorePoint>& BackupJob::getRestorePoints() const { return restorePoints; }

bool BackupJob::isEnabled() const { return enabled; }

void BackupJob::enable() { enabled = true; }
void BackupJob::disable() { enabled = false; }

void BackupJob::setName(const std::string& v) { name = v; }
void BackupJob::setSource(const std::filesystem::path& v) { source = v; }
void BackupJob::setTarget(const std::filesystem::path& v) { target = v; }

void BackupJob::addRestorePoint(const RestorePoint& p) {
    restorePoints.push_back(p);
}
