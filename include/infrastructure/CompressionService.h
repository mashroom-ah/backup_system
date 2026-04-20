#pragma once

#include <filesystem>

class CompressionService {
public:
    void compress(const std::filesystem::path& source);
};
