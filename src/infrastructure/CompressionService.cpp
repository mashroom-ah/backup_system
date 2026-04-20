#include "infrastructure/CompressionService.h"
#include <zlib.h>
#include <fstream>

void CompressionService::compress(const std::filesystem::path& source) {
    std::ifstream in(source, std::ios::binary);
    if (!in) return;

    std::string outFile = source.string() + ".gz";

    gzFile out = gzopen(outFile.c_str(), "wb");
    if (!out) return;

    char buffer[4096];
    while (in.read(buffer, sizeof(buffer))) {
        gzwrite(out, buffer, in.gcount());
    }

    if (in.gcount() > 0)
        gzwrite(out, buffer, in.gcount());

    gzclose(out);
}
