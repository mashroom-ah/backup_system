#include "infrastructure/FileService.h"
#include <stdexcept>

std::vector<std::filesystem::path> FileService::listFiles(const std::filesystem::path& dir) {
    std::vector<std::filesystem::path> files;

    if (!std::filesystem::exists(dir))
        return files;

    for (auto& entry : std::filesystem::recursive_directory_iterator(dir)) {
        if (entry.is_regular_file()) {
            files.push_back(entry.path());
        }
    }

    return files;
}

void FileService::copyFile(const std::filesystem::path& src, const std::filesystem::path& dest) {
    try {
        std::filesystem::create_directories(dest.parent_path());
        std::filesystem::copy_file(src, dest, std::filesystem::copy_options::overwrite_existing);
    } catch (...) {
        throw std::runtime_error("File copy failed (possibly file is open)");
    }
}
