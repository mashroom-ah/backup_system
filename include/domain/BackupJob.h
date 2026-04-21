#pragma once

#include <string>
#include <filesystem>
#include <vector>

#include "Schedule.h"
#include "RetentionPolicy.h"
#include "RestorePoint.h"

class BackupJob {
private:
    std::string id;
    std::string name;
    std::filesystem::path source;
    std::filesystem::path target;
    Schedule schedule;
    bool enabled;
    RetentionPolicy retention;

    std::vector<RestorePoint> restorePoints;

public:
    BackupJob(const std::string& id,
              const std::string& name,
              const std::filesystem::path& source,
              const std::filesystem::path& target,
              const Schedule& schedule,
              const RetentionPolicy& retention);

    std::string getId() const;
    std::string getName() const;

    std::filesystem::path getSource() const;
    std::filesystem::path getTarget() const;

    // Неконстантные версии (для модификации)
    Schedule& getSchedule();
    RetentionPolicy& getRetention();
    std::vector<RestorePoint>& getRestorePoints();

    // Const-версии (только для чтения)
    const Schedule& getSchedule() const;
    const RetentionPolicy& getRetention() const;
    const std::vector<RestorePoint>& getRestorePoints() const;

    bool isEnabled() const;

    void enable();
    void disable();

    void setName(const std::string&);
    void setSource(const std::filesystem::path&);
    void setTarget(const std::filesystem::path&);

    void addRestorePoint(const RestorePoint&);
};
