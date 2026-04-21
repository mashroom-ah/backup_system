#include "infrastructure/DiffService.h"
#include "infrastructure/HashService.h"

std::vector<std::filesystem::path> DiffService::getChangedFiles(
    const std::vector<std::filesystem::path>& files) {

    HashService hashService;
    std::vector<std::filesystem::path> changed;

    for (const auto& file : files) {
        auto hash = hashService.calculateHash(file);
        auto pathStr = file.string();

        if (previousHashes.find(pathStr) == previousHashes.end() ||
            previousHashes[pathStr] != hash) {

            changed.push_back(file);
            previousHashes[pathStr] = hash;
        }
    }

    return changed;
}
