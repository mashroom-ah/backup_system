#include "infrastructure/DiffService.h"
#include "infrastructure/HashService.h"
#include <unordered_map>

std::vector<std::filesystem::path> DiffService::getChangedFiles(
    const std::vector<std::filesystem::path>& sources,
    const std::filesystem::path& previousBackupPath) {

    HashService hashService;
    std::vector<std::filesystem::path> changed;

    std::unordered_map<std::string, std::string> oldHashes;

    for (auto& file : std::filesystem::recursive_directory_iterator(previousBackupPath)) {
        if (file.is_regular_file()) {
            oldHashes[file.path().filename().string()] =
                hashService.calculateHash(file.path());
        }
    }

    for (auto& file : sources) {
        std::string name = file.filename().string();
        std::string newHash = hashService.calculateHash(file);

        if (oldHashes.find(name) == oldHashes.end() || oldHashes[name] != newHash) {
            changed.push_back(file);
        }
    }

    return changed;
}
