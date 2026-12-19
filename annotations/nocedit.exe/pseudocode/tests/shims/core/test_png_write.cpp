// =============================================================================
// PNG WRITE — RGB pixels as a PNG any reader takes
// =============================================================================
//
// The file is read back here the way a reader would: the signature, each
// chunk's length, type and CRC, the header's fields, and the image data
// inflated from its stored blocks, checked against its Adler-32 and the pixels
// given.

#include "core/png_write.h"
#include "nocturne_test.h"

#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

namespace {

using Bytes = std::vector<unsigned char>;

std::uint32_t big32(const Bytes &b, size_t at) {
    return (std::uint32_t(b[at]) << 24) | (std::uint32_t(b[at + 1]) << 16) |
           (std::uint32_t(b[at + 2]) << 8) | std::uint32_t(b[at + 3]);
}

// CRC-32 bit by bit, as the PNG specification gives it.
std::uint32_t crc(const unsigned char *data, size_t size) {
    std::uint32_t c = 0xffffffffu;
    for (size_t i = 0; i < size; ++i) {
        c ^= data[i];
        for (int k = 0; k < 8; ++k)
            c = (c & 1u) ? 0xedb88320u ^ (c >> 1) : c >> 1;
    }
    return c ^ 0xffffffffu;
}

struct Chunk {
    std::string type;
    Bytes data;
};

// The file written for `rgb`, `width` x `height`, read back.
Bytes written(const Bytes &rgb, int width, int height) {
    std::FILE *f = std::tmpfile();
    CHECK(nocturne_png_write(f, rgb.data(), width, height));
    std::rewind(f);
    Bytes out;
    int c;
    while ((c = std::fgetc(f)) != EOF)
        out.push_back(static_cast<unsigned char>(c));
    std::fclose(f);
    return out;
}

// Its chunks, each CRC checked.
std::vector<Chunk> chunks_of(const Bytes &png) {
    std::vector<Chunk> chunks;
    size_t at = 8;
    while (at < png.size()) {
        const std::uint32_t size = big32(png, at);
        Chunk chunk;
        chunk.type.assign(png.begin() + at + 4, png.begin() + at + 8);
        chunk.data.assign(png.begin() + at + 8, png.begin() + at + 8 + size);
        CHECK_EQ(big32(png, at + 8 + size), crc(png.data() + at + 4, size + 4));
        chunks.push_back(chunk);
        at += 12 + size;
    }
    return chunks;
}

// The zlib stream's stored blocks put back together, its Adler-32 checked.
Bytes inflated(const Bytes &z) {
    CHECK_EQ(int(z[0]), 0x78);
    CHECK_EQ((z[0] * 256 + z[1]) % 31, 0);
    Bytes out;
    size_t at = 2;
    bool last = false;
    while (!last) {
        last = (z[at] & 1) != 0;
        CHECK_EQ(int(z[at] & 6), 0); // stored
        const unsigned size = z[at + 1] | (z[at + 2] << 8);
        const unsigned check = z[at + 3] | (z[at + 4] << 8);
        CHECK_EQ(size ^ 0xffffu, check);
        out.insert(out.end(), z.begin() + at + 5, z.begin() + at + 5 + size);
        at += 5 + size;
    }
    std::uint32_t a = 1, b = 0;
    for (unsigned char byte : out) {
        a = (a + byte) % 65521;
        b = (b + a) % 65521;
    }
    CHECK_EQ(big32(z, at), (b << 16) | a);
    CHECK_EQ(at + 4, z.size());
    return out;
}

Bytes pattern(int width, int height) {
    Bytes rgb(size_t(width) * size_t(height) * 3);
    for (size_t i = 0; i < rgb.size(); ++i)
        rgb[i] = static_cast<unsigned char>(i * 7 + 3);
    return rgb;
}

void check_image(int width, int height, size_t blocks) {
    const Bytes rgb = pattern(width, height);
    const Bytes png = written(rgb, width, height);
    const unsigned char signature[] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1a, '\n'};
    CHECK(Bytes(png.begin(), png.begin() + 8) == Bytes(signature, signature + 8));
    const std::vector<Chunk> chunks = chunks_of(png);
    CHECK_EQ(chunks.size(), size_t{3});
    CHECK_EQ(chunks[0].type, std::string("IHDR"));
    CHECK_EQ(big32(chunks[0].data, 0), std::uint32_t(width));
    CHECK_EQ(big32(chunks[0].data, 4), std::uint32_t(height));
    CHECK(Bytes(chunks[0].data.begin() + 8, chunks[0].data.end()) == Bytes({8, 2, 0, 0, 0}));
    CHECK_EQ(chunks[1].type, std::string("IDAT"));
    CHECK_EQ(chunks[2].type, std::string("IEND"));
    CHECK(chunks[2].data.empty());
    const Bytes raw = inflated(chunks[1].data);
    const size_t row = size_t(width) * 3;
    CHECK_EQ(raw.size(), (row + 1) * size_t(height));
    for (int y = 0; y < height; ++y) {
        CHECK_EQ(int(raw[y * (row + 1)]), 0); // no filter
        CHECK(Bytes(raw.begin() + y * (row + 1) + 1, raw.begin() + (y + 1) * (row + 1)) ==
              Bytes(rgb.begin() + y * row, rgb.begin() + (y + 1) * row));
    }
    // Stored blocks hold 65535 bytes at most.
    CHECK_EQ((raw.size() + 65534) / 65535, blocks);
}

} // namespace

NOCTURNE_TEST(a_small_image_is_one_stored_block) {
    check_image(2, 3, 1);
}

NOCTURNE_TEST(a_large_image_takes_as_many_blocks_as_it_needs) {
    check_image(200, 120, 2);
}

#if defined(__linux__)
// A disk that takes nothing is a failed write, whether it fails as the bytes go
// out or only when they are flushed.
NOCTURNE_TEST(a_write_that_fails_is_reported) {
    std::FILE *full = std::fopen("/dev/full", "wb");
    CHECK(full != nullptr);
    const Bytes large = pattern(200, 120);
    CHECK(!nocturne_png_write(full, large.data(), 200, 120));
    std::fclose(full);
    full = std::fopen("/dev/full", "wb");
    const Bytes small = pattern(1, 1);
    CHECK(!nocturne_png_write(full, small.data(), 1, 1));
    std::fclose(full);
}
#endif

NOCTURNE_TEST_MAIN()
