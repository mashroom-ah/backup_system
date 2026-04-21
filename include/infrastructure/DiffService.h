#pragma once

#include <vector>
#include <filesystem>
#include <unordered_map>

class DiffService {
private:
    std::unordered_map<std::string, std::string> previousHashes;

public:
    std::vector<std::filesystem::path> getChangedFiles(
        const std::vector<std::filesystem::path>& files);
};
