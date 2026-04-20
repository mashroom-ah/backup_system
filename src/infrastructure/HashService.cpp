#include "infrastructure/HashService.h"
#include <fstream>

static unsigned int crc32(const std::string& data) {
    unsigned int crc = 0xFFFFFFFF;

    for (unsigned char c : data) {
        crc ^= c;
        for (int i = 0; i < 8; i++)
            crc = (crc >> 1) ^ (0xEDB88320 & -(crc & 1));
    }

    return ~crc;
}

std::string HashService::calculateHash(const std::filesystem::path& file) {
    std::ifstream in(file, std::ios::binary);
    if (!in)
        return "";

    std::string data((std::istreambuf_iterator<char>(in)),
                     std::istreambuf_iterator<char>());

    return std::to_string(crc32(data));
}
