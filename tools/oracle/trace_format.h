#pragma once

#include <cstdint>
#include <cstring>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "guest_arena.h"

namespace botw::oracle {

static constexpr char TRACE_MAGIC[8] = {'B', 'O', 'T', 'W', 'T', 'R', 'C', '1'};
static constexpr uint32_t TRACE_VERSION = 1u;

struct TraceMemPatch {
    uint32_t addr = 0;
    std::vector<uint8_t> bytes;
};

struct TraceOutWrite {
    // mode == 0: write relative to gpr[arg_idx] + offset (works across PPC stack and GuestLocal).
    // mode == 1: write to absolute guest address `offset`.
    uint8_t mode = 0;
    uint8_t arg_idx = 0;
    uint32_t offset = 0;
    std::vector<uint8_t> bytes;
};

struct TraceCallMock {
    uint32_t target = 0; // 0 = wildcard target
    uint32_t ret_r3 = 0;
    uint32_t ret_r4 = 0;
    double ret_f1 = 0.0;
    std::vector<TraceOutWrite> out_writes;
};

struct TraceCase {
    uint32_t entry_addr = 0;
    uint32_t gpr[8] = {};
    double fpr[8] = {};
    std::vector<TraceMemPatch> mem_patches;
    std::vector<TraceCallMock> calls;
};

namespace detail {

template <typename T> bool write_pod(std::ostream& os, const T& v) {
    os.write(reinterpret_cast<const char*>(&v), sizeof(T));
    return static_cast<bool>(os);
}

template <typename T> bool read_pod(std::istream& is, T& v) {
    is.read(reinterpret_cast<char*>(&v), sizeof(T));
    return static_cast<bool>(is);
}

} // namespace detail

inline bool save_trace_file(const std::string& path, const std::vector<TraceCase>& cases,
                            std::string& error) {
    std::ofstream os(path, std::ios::binary);
    if (!os) {
        error = "failed to open trace file for writing: " + path;
        return false;
    }
    os.write(TRACE_MAGIC, sizeof(TRACE_MAGIC));
    uint32_t ver = TRACE_VERSION;
    uint32_t ncases = static_cast<uint32_t>(cases.size());
    if (!detail::write_pod(os, ver) || !detail::write_pod(os, ncases)) {
        error = "failed writing trace header";
        return false;
    }
    for (const auto& tc : cases) {
        if (!detail::write_pod(os, tc.entry_addr))
            return false;
        for (int i = 0; i < 8; ++i)
            if (!detail::write_pod(os, tc.gpr[i]))
                return false;
        for (int i = 0; i < 8; ++i)
            if (!detail::write_pod(os, tc.fpr[i]))
                return false;
        uint32_t np = static_cast<uint32_t>(tc.mem_patches.size());
        if (!detail::write_pod(os, np))
            return false;
        for (const auto& mp : tc.mem_patches) {
            uint32_t len = static_cast<uint32_t>(mp.bytes.size());
            if (!detail::write_pod(os, mp.addr) || !detail::write_pod(os, len))
                return false;
            if (len > 0)
                os.write(reinterpret_cast<const char*>(mp.bytes.data()), len);
        }
        uint32_t nc = static_cast<uint32_t>(tc.calls.size());
        if (!detail::write_pod(os, nc))
            return false;
        for (const auto& cm : tc.calls) {
            if (!detail::write_pod(os, cm.target) || !detail::write_pod(os, cm.ret_r3) ||
                !detail::write_pod(os, cm.ret_r4) || !detail::write_pod(os, cm.ret_f1))
                return false;
            uint32_t nw = static_cast<uint32_t>(cm.out_writes.size());
            if (!detail::write_pod(os, nw))
                return false;
            for (const auto& ow : cm.out_writes) {
                uint16_t pad = 0;
                uint32_t len = static_cast<uint32_t>(ow.bytes.size());
                if (!detail::write_pod(os, ow.mode) || !detail::write_pod(os, ow.arg_idx) ||
                    !detail::write_pod(os, pad) || !detail::write_pod(os, ow.offset) ||
                    !detail::write_pod(os, len))
                    return false;
                if (len > 0)
                    os.write(reinterpret_cast<const char*>(ow.bytes.data()), len);
            }
        }
    }
    if (!os) {
        error = "I/O error writing trace file: " + path;
        return false;
    }
    return true;
}

inline bool load_trace_file(const std::string& path,
                            std::unordered_map<uint32_t, std::vector<TraceCase>>& by_entry,
                            std::string& error) {
    std::ifstream is(path, std::ios::binary);
    if (!is) {
        error = "failed to open trace file: " + path;
        return false;
    }
    char magic[8] = {};
    is.read(magic, sizeof(magic));
    if (!is || std::memcmp(magic, TRACE_MAGIC, sizeof(TRACE_MAGIC)) != 0) {
        error = "invalid trace magic (expected BOTWTRC1): " + path;
        return false;
    }
    uint32_t ver = 0, ncases = 0;
    if (!detail::read_pod(is, ver) || !detail::read_pod(is, ncases)) {
        error = "truncated trace header: " + path;
        return false;
    }
    if (ver != TRACE_VERSION) {
        error = "unsupported trace version " + std::to_string(ver);
        return false;
    }
    for (uint32_t ci = 0; ci < ncases; ++ci) {
        TraceCase tc;
        if (!detail::read_pod(is, tc.entry_addr)) {
            error = "truncated trace case header";
            return false;
        }
        for (int i = 0; i < 8; ++i)
            if (!detail::read_pod(is, tc.gpr[i]))
                return false;
        for (int i = 0; i < 8; ++i)
            if (!detail::read_pod(is, tc.fpr[i]))
                return false;
        uint32_t np = 0;
        if (!detail::read_pod(is, np) || np > (1u << 20)) {
            error = "invalid trace mem_patch count";
            return false;
        }
        tc.mem_patches.resize(np);
        for (uint32_t pi = 0; pi < np; ++pi) {
            uint32_t len = 0;
            if (!detail::read_pod(is, tc.mem_patches[pi].addr) || !detail::read_pod(is, len) ||
                len > (16u << 20)) {
                error = "invalid trace mem_patch length";
                return false;
            }
            tc.mem_patches[pi].bytes.resize(len);
            if (len > 0 && !is.read(reinterpret_cast<char*>(tc.mem_patches[pi].bytes.data()), len))
                return false;
        }
        uint32_t nc = 0;
        if (!detail::read_pod(is, nc) || nc > (1u << 20)) {
            error = "invalid trace call_mock count";
            return false;
        }
        tc.calls.resize(nc);
        for (uint32_t ki = 0; ki < nc; ++ki) {
            auto& cm = tc.calls[ki];
            if (!detail::read_pod(is, cm.target) || !detail::read_pod(is, cm.ret_r3) ||
                !detail::read_pod(is, cm.ret_r4) || !detail::read_pod(is, cm.ret_f1))
                return false;
            uint32_t nw = 0;
            if (!detail::read_pod(is, nw) || nw > 4096u) {
                error = "invalid trace out_write count";
                return false;
            }
            cm.out_writes.resize(nw);
            for (uint32_t wi = 0; wi < nw; ++wi) {
                uint16_t pad = 0;
                uint32_t len = 0;
                auto& ow = cm.out_writes[wi];
                if (!detail::read_pod(is, ow.mode) || !detail::read_pod(is, ow.arg_idx) ||
                    !detail::read_pod(is, pad) || !detail::read_pod(is, ow.offset) ||
                    !detail::read_pod(is, len) || len > (1u << 20))
                    return false;
                ow.bytes.resize(len);
                if (len > 0 && !is.read(reinterpret_cast<char*>(ow.bytes.data()), len))
                    return false;
            }
        }
        by_entry[tc.entry_addr].push_back(std::move(tc));
    }
    return true;
}

inline void apply_trace_out_writes(GuestArena& arena, const TraceCallMock& cm,
                                   const uint32_t gpr[8]) {
    for (const auto& ow : cm.out_writes) {
        if (ow.bytes.empty())
            continue;
        uint32_t dst = 0;
        if (ow.mode == 0) {
            if (ow.arg_idx >= 8)
                continue;
            uint32_t base = gpr[ow.arg_idx];
            if (base == 0)
                continue;
            dst = base + ow.offset;
        } else {
            dst = ow.offset;
        }
        for (size_t i = 0; i < ow.bytes.size(); ++i) {
            uint32_t a = dst + static_cast<uint32_t>(i);
            if (arena.is_mapped(a))
                arena.w8(a, ow.bytes[i]);
        }
    }
}

} // namespace botw::oracle
