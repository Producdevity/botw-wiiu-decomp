#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace botw::oracle {

struct RpxSection {
    uint32_t index = 0;
    std::string name;
    uint32_t type = 0;
    uint32_t flags = 0;
    uint32_t addr = 0;
    uint32_t size = 0;
    uint32_t link = 0;
    uint32_t info = 0;
    std::vector<uint8_t> data;
};

struct RpxSymbol {
    std::string name;
    uint32_t value = 0;
    uint32_t size = 0;
    uint8_t info = 0;
    uint16_t shndx = 0;
};

struct RpxImport {
    std::string lib;
    std::string name;
    uint32_t addr = 0;
    bool is_data = false;
};

struct RpxImage {
    uint32_t entry = 0;
    std::string sha256;
    std::vector<RpxSection> sections;
    std::vector<RpxSymbol> symbols;
    std::unordered_map<uint32_t, RpxImport> imports_by_addr;

    uint32_t text_addr = 0;
    uint32_t text_size = 0;
    const uint8_t* text_bytes = nullptr;

    bool read_u32(uint32_t addr, uint32_t& out) const;
    bool is_text(uint32_t addr) const {
        return addr >= text_addr && addr + 4 <= text_addr + text_size && (addr & 3u) == 0;
    }
};

std::string sha256_hex(const uint8_t* data, size_t len);
bool load_rpx(const std::string& path, RpxImage& out, std::string& error,
              const std::string& expected_sha256 = "");

} // namespace botw::oracle
