#pragma once

#include <filesystem>
#include <vector>

class DiffService {
public:
    std::vector<std::filesystem::path> getChangedFiles(
        const std::vector<std::filesystem::path>& sources,
        const std::filesystem::path& previousBackupPath
        );
};
