// =============================================================================
// PNG WRITE — implementation
// =============================================================================
//
// See png_write.h.

#include "core/png_write.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <vector>

namespace {

constexpr unsigned char kSignature[] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1a, '\n'};

// IHDR: 8 bits a channel, colour type 2 (RGB), deflate, adaptive filtering, no
// interlace.
constexpr unsigned char kBitDepth = 8;
constexpr unsigned char kColourRgb = 2;

// A stored deflate block holds at most this many bytes.
constexpr std::size_t kMostStored = 65535;

// zlib's header for deflate with a 32K window and no preset dictionary, its
// check bits making it a multiple of 31.
constexpr unsigned char kZlibHeader[] = {0x78, 0x01};

constexpr std::uint32_t kAdlerModulus = 65521;

// The CRC-32 polynomial PNG uses, reflected.
constexpr std::uint32_t kCrcPolynomial = 0xedb88320u;

std::uint32_t crc32(const unsigned char *data, std::size_t size) {
    static const std::array<std::uint32_t, 256> table = [] {
        std::array<std::uint32_t, 256> made{};
        for (std::uint32_t n = 0; n < made.size(); ++n) {
            std::uint32_t c = n;
            for (int k = 0; k < 8; ++k) {
                c = (c & 1u) != 0 ? kCrcPolynomial ^ (c >> 1) : c >> 1;
            }
            made[n] = c;
        }
        return made;
    }();
    std::uint32_t crc = 0xffffffffu;
    for (std::size_t i = 0; i < size; ++i) {
        crc = table[(crc ^ data[i]) & 0xffu] ^ (crc >> 8);
    }
    return crc ^ 0xffffffffu;
}

void put32(std::vector<unsigned char> &out, std::uint32_t value) {
    out.push_back(static_cast<unsigned char>(value >> 24));
    out.push_back(static_cast<unsigned char>(value >> 16));
    out.push_back(static_cast<unsigned char>(value >> 8));
    out.push_back(static_cast<unsigned char>(value));
}

void put_chunk(std::vector<unsigned char> &png, const char *type,
               const std::vector<unsigned char> &data) {
    put32(png, static_cast<std::uint32_t>(data.size()));
    const std::size_t typed = png.size();
    png.insert(png.end(), type, type + 4);
    png.insert(png.end(), data.begin(), data.end());
    put32(png, crc32(png.data() + typed, png.size() - typed));
}

// `raw` as a zlib stream of stored deflate blocks.
std::vector<unsigned char> stored(const std::vector<unsigned char> &raw) {
    std::vector<unsigned char> out(std::begin(kZlibHeader), std::end(kZlibHeader));
    std::size_t done = 0;
    do {
        const std::size_t size = std::min(kMostStored, raw.size() - done);
        out.push_back(done + size == raw.size() ? 1 : 0);
        out.push_back(static_cast<unsigned char>(size));
        out.push_back(static_cast<unsigned char>(size >> 8));
        out.push_back(static_cast<unsigned char>(~size));
        out.push_back(static_cast<unsigned char>(~size >> 8));
        out.insert(out.end(), raw.begin() + static_cast<std::ptrdiff_t>(done),
                   raw.begin() + static_cast<std::ptrdiff_t>(done + size));
        done += size;
    } while (done < raw.size());
    std::uint32_t a = 1;
    std::uint32_t b = 0;
    for (const unsigned char byte : raw) {
        a = (a + byte) % kAdlerModulus;
        b = (b + a) % kAdlerModulus;
    }
    put32(out, (b << 16) | a);
    return out;
}

} // namespace

bool nocturne_png_write(std::FILE *out, const unsigned char *rgb, int width, int height) {
    std::vector<unsigned char> header;
    put32(header, static_cast<std::uint32_t>(width));
    put32(header, static_cast<std::uint32_t>(height));
    header.insert(header.end(), {kBitDepth, kColourRgb, 0, 0, 0});

    // Each row behind filter 0, none.
    const std::size_t row_bytes = static_cast<std::size_t>(width) * 3;
    std::vector<unsigned char> raw;
    raw.reserve((row_bytes + 1) * static_cast<std::size_t>(height));
    for (int y = 0; y < height; ++y) {
        raw.push_back(0);
        const unsigned char *row = rgb + (row_bytes * static_cast<std::size_t>(y));
        raw.insert(raw.end(), row, row + row_bytes);
    }

    std::vector<unsigned char> png(std::begin(kSignature), std::end(kSignature));
    put_chunk(png, "IHDR", header);
    put_chunk(png, "IDAT", stored(raw));
    put_chunk(png, "IEND", {});
    return std::fwrite(png.data(), 1, png.size(), out) == png.size() && std::fflush(out) == 0;
}
