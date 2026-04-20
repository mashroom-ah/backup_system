#pragma once

#include <vector>
#include <filesystem>  // ← добавьте эту строку
#include "domain/RestorePoint.h"

class StorageService {
public:
    std::vector<RestorePoint> getRestorePoints(const std::filesystem::path& jobPath);
};
