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

    Schedule& getSchedule();
    RetentionPolicy& getRetention();

    bool isEnabled() const;

    void enable();
    void disable();
};
