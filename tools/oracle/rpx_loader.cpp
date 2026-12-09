#include "rpx_loader.h"

#include <zlib.h>

#include <algorithm>
#include <array>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace botw::oracle {

namespace {

constexpr uint32_t SHT_PROGBITS = 1;
constexpr uint32_t SHT_SYMTAB = 2;
constexpr uint32_t SHT_RELA = 4;
constexpr uint32_t SHT_NOBITS = 8;
constexpr uint32_t SHT_RPL_IMPORTS = 0x80000002u;

constexpr uint32_t SHF_WRITE = 1;
constexpr uint32_t SHF_ALLOC = 2;
constexpr uint32_t SHF_EXECINSTR = 4;
constexpr uint32_t SHF_RPL_ZLIB = 0x08000000u;

constexpr uint32_t R_PPC_NONE = 0;
constexpr uint32_t R_PPC_ADDR32 = 1;
constexpr uint32_t R_PPC_ADDR16_LO = 4;
constexpr uint32_t R_PPC_ADDR16_HI = 5;
constexpr uint32_t R_PPC_ADDR16_HA = 6;
constexpr uint32_t R_PPC_REL24 = 10;
constexpr uint32_t R_PPC_REL14 = 11;
constexpr uint32_t R_PPC_REL32 = 26;
constexpr uint32_t R_PPC_GHS_REL16_HA = 251;
constexpr uint32_t R_PPC_GHS_REL16_HI = 252;
constexpr uint32_t R_PPC_GHS_REL16_LO = 253;

uint16_t be16(const uint8_t* p) { return static_cast<uint16_t>((uint16_t(p[0]) << 8) | p[1]); }

uint32_t be32(const uint8_t* p) {
    return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | p[3];
}

void put_be16(uint8_t* p, uint16_t v) {
    p[0] = static_cast<uint8_t>(v >> 8);
    p[1] = static_cast<uint8_t>(v & 0xFFu);
}

void put_be32(uint8_t* p, uint32_t v) {
    p[0] = static_cast<uint8_t>(v >> 24);
    p[1] = static_cast<uint8_t>((v >> 16) & 0xFFu);
    p[2] = static_cast<uint8_t>((v >> 8) & 0xFFu);
    p[3] = static_cast<uint8_t>(v & 0xFFu);
}

inline uint32_t rotr32(uint32_t x, uint32_t n) { return (x >> n) | (x << (32 - n)); }

constexpr std::array<uint32_t, 64> K256 = {
    0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu, 0x59f111f1u, 0x923f82a4u,
    0xab1c5ed5u, 0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u, 0x72be5d74u, 0x80deb1feu,
    0x9bdc06a7u, 0xc19bf174u, 0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu, 0x2de92c6fu,
    0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau, 0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u,
    0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u, 0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu,
    0x53380d13u, 0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u, 0xa2bfe8a1u, 0xa81a664bu,
    0xc24b8b70u, 0xc76c51a3u, 0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u, 0x19a4c116u,
    0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
    0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u, 0x90befffau, 0xa4506cebu, 0xbef9a3f7u,
    0xc67178f2u,
};

void sha256_block(uint32_t state[8], const uint8_t block[64]) {
    uint32_t w[64];
    for (int i = 0; i < 16; ++i)
        w[i] = be32(block + i * 4);
    for (int i = 16; i < 64; ++i) {
        uint32_t s0 = rotr32(w[i - 15], 7) ^ rotr32(w[i - 15], 18) ^ (w[i - 15] >> 3);
        uint32_t s1 = rotr32(w[i - 2], 17) ^ rotr32(w[i - 2], 19) ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    uint32_t a = state[0], b = state[1], c = state[2], d = state[3];
    uint32_t e = state[4], f = state[5], g = state[6], h = state[7];
    for (int i = 0; i < 64; ++i) {
        uint32_t S1 = rotr32(e, 6) ^ rotr32(e, 11) ^ rotr32(e, 25);
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t t1 = h + S1 + ch + K256[i] + w[i];
        uint32_t S0 = rotr32(a, 2) ^ rotr32(a, 13) ^ rotr32(a, 22);
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint32_t t2 = S0 + maj;
        h = g;
        g = f;
        f = e;
        e = d + t1;
        d = c;
        c = b;
        b = a;
        a = t1 + t2;
    }
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
    state[5] += f;
    state[6] += g;
    state[7] += h;
}

std::string cstr_at(const std::vector<uint8_t>& buf, uint32_t off) {
    if (off >= buf.size())
        return {};
    size_t end = off;
    while (end < buf.size() && buf[end] != 0)
        ++end;
    return std::string(reinterpret_cast<const char*>(buf.data() + off), end - off);
}

} // namespace

std::string sha256_hex(const uint8_t* data, size_t len) {
    uint32_t state[8] = {0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
                         0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u};
    size_t pos = 0;
    while (pos + 64 <= len) {
        sha256_block(state, data + pos);
        pos += 64;
    }
    uint8_t tail[128] = {};
    size_t rem = len - pos;
    if (rem > 0)
        std::memcpy(tail, data + pos, rem);
    tail[rem] = 0x80u;
    size_t total_tail = (rem < 56) ? 64 : 128;
    uint64_t bit_len = uint64_t(len) * 8u;
    for (int i = 0; i < 8; ++i) {
        tail[total_tail - 8 + i] = static_cast<uint8_t>((bit_len >> (56 - i * 8)) & 0xFFu);
    }
    sha256_block(state, tail);
    if (total_tail == 128)
        sha256_block(state, tail + 64);
    std::ostringstream oss;
    oss << std::hex << std::setfill('0');
    for (uint32_t s : state)
        oss << std::setw(8) << s;
    return oss.str();
}

bool RpxImage::read_u32(uint32_t addr, uint32_t& out) const {
    if (is_text(addr)) {
        out = be32(text_bytes + (addr - text_addr));
        return true;
    }
    for (const auto& s : sections) {
        if ((s.flags & SHF_ALLOC) && s.type != SHT_RPL_IMPORTS && addr >= s.addr &&
            addr + 4 <= s.addr + s.size) {
            if (s.type == SHT_NOBITS || s.data.empty()) {
                out = 0;
                return true;
            }
            out = be32(s.data.data() + (addr - s.addr));
            return true;
        }
    }
    return false;
}

bool load_rpx(const std::string& path, RpxImage& out, std::string& error,
              const std::string& expected_sha256) {
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    if (!in) {
        error = "failed to open RPX: " + path;
        return false;
    }
    std::streamsize fsize = in.tellg();
    if (fsize < 52) {
        error = "RPX file too small";
        return false;
    }
    in.seekg(0);
    std::vector<uint8_t> raw(static_cast<size_t>(fsize));
    if (!in.read(reinterpret_cast<char*>(raw.data()), fsize)) {
        error = "failed to read RPX bytes";
        return false;
    }
    out.sha256 = sha256_hex(raw.data(), raw.size());
    if (!expected_sha256.empty() && out.sha256 != expected_sha256) {
        error = "RPX SHA-256 mismatch: got " + out.sha256 + ", expected " + expected_sha256;
        return false;
    }
    if (raw[0] != 0x7F || raw[1] != 'E' || raw[2] != 'L' || raw[3] != 'F' || raw[4] != 1 ||
        raw[5] != 2) {
        error = "not a 32-bit big-endian ELF";
        return false;
    }
    uint16_t e_machine = be16(raw.data() + 18);
    if (e_machine != 20) {
        error = "not a PowerPC ELF";
        return false;
    }
    out.entry = be32(raw.data() + 24);
    uint32_t shoff = be32(raw.data() + 32);
    uint16_t shentsize = be16(raw.data() + 46);
    uint16_t shnum = be16(raw.data() + 48);
    uint16_t shstrndx = be16(raw.data() + 50);
    if (shoff + uint64_t(shnum) * shentsize > raw.size() || shstrndx >= shnum) {
        error = "corrupt ELF section header table";
        return false;
    }

    out.sections.clear();
    out.sections.resize(shnum);
    std::vector<uint32_t> name_offs(shnum, 0);
    for (uint32_t i = 0; i < shnum; ++i) {
        const uint8_t* sh = raw.data() + shoff + i * shentsize;
        RpxSection& s = out.sections[i];
        s.index = i;
        name_offs[i] = be32(sh + 0);
        s.type = be32(sh + 4);
        s.flags = be32(sh + 8);
        s.addr = be32(sh + 12);
        uint32_t off = be32(sh + 16);
        uint32_t size = be32(sh + 20);
        s.link = be32(sh + 24);
        s.info = be32(sh + 28);
        s.size = size;
        if (s.type != SHT_NOBITS && size > 0) {
            if (off + uint64_t(size) > raw.size()) {
                error = "section exceeds file bounds";
                return false;
            }
            if (s.flags & SHF_RPL_ZLIB) {
                if (size < 4) {
                    error = "truncated zlib section";
                    return false;
                }
                uint32_t usize = be32(raw.data() + off);
                s.data.resize(usize);
                uLongf dest_len = usize;
                int zrc = uncompress(s.data.data(), &dest_len, raw.data() + off + 4, size - 4);
                if (zrc != Z_OK || dest_len != usize) {
                    error = "zlib decompression failed for section " + std::to_string(i);
                    return false;
                }
                s.size = usize;
            } else {
                s.data.assign(raw.data() + off, raw.data() + off + size);
            }
        }
    }

    const auto& shstr = out.sections[shstrndx].data;
    for (uint32_t i = 0; i < shnum; ++i) {
        out.sections[i].name = cstr_at(shstr, name_offs[i]);
    }

    out.symbols.clear();
    for (const auto& s : out.sections) {
        if (s.type == SHT_SYMTAB && s.link < shnum) {
            const auto& strtab = out.sections[s.link].data;
            size_t count = s.data.size() / 16;
            out.symbols.reserve(count);
            for (size_t j = 0; j < count; ++j) {
                const uint8_t* p = s.data.data() + j * 16;
                RpxSymbol sym;
                sym.name = cstr_at(strtab, be32(p + 0));
                sym.value = be32(p + 4);
                sym.size = be32(p + 8);
                sym.info = p[12];
                sym.shndx = be16(p + 14);
                out.symbols.push_back(std::move(sym));
            }
            break;
        }
    }

    out.imports_by_addr.clear();
    for (const auto& sym : out.symbols) {
        if (sym.shndx > 0 && sym.shndx < shnum && out.sections[sym.shndx].type == SHT_RPL_IMPORTS) {
            const auto& sec = out.sections[sym.shndx];
            RpxImport imp;
            auto pos = sec.name.find('_');
            imp.lib = (pos != std::string::npos) ? sec.name.substr(pos + 1) : sec.name;
            imp.name = sym.name;
            imp.addr = sym.value;
            imp.is_data = sec.name.rfind(".dimport", 0) == 0;
            out.imports_by_addr[imp.addr] = std::move(imp);
        }
    }

    // Apply RPX relocations so linked code/data holds true runtime targets (including import stub
    // addresses).
    for (const auto& s : out.sections) {
        if (s.type != SHT_RELA || s.info >= shnum)
            continue;
        RpxSection& target = out.sections[s.info];
        if (target.data.empty() || !(target.flags & SHF_ALLOC) || target.type == SHT_RPL_IMPORTS)
            continue;
        size_t count = s.data.size() / 12;
        for (size_t j = 0; j < count; ++j) {
            const uint8_t* p = s.data.data() + j * 12;
            uint32_t off = be32(p + 0);
            uint32_t rinfo = be32(p + 4);
            int32_t addend = static_cast<int32_t>(be32(p + 8));
            uint32_t rtype = rinfo & 0xFFu;
            uint32_t sym_idx = rinfo >> 8;
            if (rtype == R_PPC_NONE || sym_idx >= out.symbols.size())
                continue;
            if (off < target.addr || off >= target.addr + target.data.size())
                continue;
            uint32_t rel_off = off - target.addr;
            uint32_t S = out.symbols[sym_idx].value;
            uint32_t val = static_cast<uint32_t>(S + addend);
            uint8_t* dst = target.data.data() + rel_off;

            switch (rtype) {
            case R_PPC_ADDR32:
                if (rel_off + 4 <= target.data.size())
                    put_be32(dst, val);
                break;
            case R_PPC_ADDR16_LO:
                if (rel_off + 2 <= target.data.size())
                    put_be16(dst, uint16_t(val & 0xFFFFu));
                break;
            case R_PPC_ADDR16_HI:
                if (rel_off + 2 <= target.data.size())
                    put_be16(dst, uint16_t(val >> 16));
                break;
            case R_PPC_ADDR16_HA:
                if (rel_off + 2 <= target.data.size())
                    put_be16(dst, uint16_t((val + 0x8000u) >> 16));
                break;
            case R_PPC_REL24:
                if (rel_off + 4 <= target.data.size()) {
                    uint32_t insn = be32(dst);
                    uint32_t delta = val - off;
                    insn = (insn & 0xFC000003u) | (delta & 0x03FFFFFCu);
                    put_be32(dst, insn);
                }
                break;
            case R_PPC_REL14:
                if (rel_off + 4 <= target.data.size()) {
                    uint32_t insn = be32(dst);
                    uint32_t delta = val - off;
                    insn = (insn & 0xFFFF0003u) | (delta & 0x0000FFFCu);
                    put_be32(dst, insn);
                }
                break;
            case R_PPC_REL32:
                if (rel_off + 4 <= target.data.size())
                    put_be32(dst, val - off);
                break;
            case R_PPC_GHS_REL16_LO:
                if (rel_off + 2 <= target.data.size())
                    put_be16(dst, uint16_t((val - off) & 0xFFFFu));
                break;
            case R_PPC_GHS_REL16_HI:
                if (rel_off + 2 <= target.data.size())
                    put_be16(dst, uint16_t((val - off) >> 16));
                break;
            case R_PPC_GHS_REL16_HA:
                if (rel_off + 2 <= target.data.size())
                    put_be16(dst, uint16_t(((val - off) + 0x8000u) >> 16));
                break;
            default:
                break;
            }
        }
    }

    for (const auto& s : out.sections) {
        if (s.name == ".text" && (s.flags & SHF_EXECINSTR) && (s.flags & SHF_ALLOC)) {
            out.text_addr = s.addr;
            out.text_size = s.size;
            out.text_bytes = s.data.data();
            break;
        }
    }
    if (!out.text_bytes || out.text_size == 0) {
        error = "missing .text section in RPX";
        return false;
    }
    return true;
}

} // namespace botw::oracle
