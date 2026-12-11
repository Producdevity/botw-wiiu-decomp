#include <dlfcn.h>

#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "botw/abi.h"
#include "guest_arena.h"
#include "ppc_vm.h"
#include "rpx_loader.h"

namespace {

using namespace botw::oracle;

struct SplitMix64 {
    uint64_t s;
    explicit SplitMix64(uint64_t seed) : s(seed) {}
    uint64_t next() {
        uint64_t z = (s += 0x9e3779b97f4a7c15ull);
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
        return z ^ (z >> 31);
    }
    uint32_t u32() { return static_cast<uint32_t>(next()); }
    float f32_nice() {
        static constexpr float EDGE[] = {0.0f,  -0.0f, 1.0f,   -1.0f,   0.5f,
                                         -0.5f, 2.0f,  100.0f, -100.0f, 1e-5f};
        uint32_t r = u32();
        if ((r & 7u) == 0)
            return EDGE[(r >> 3) % (sizeof(EDGE) / sizeof(EDGE[0]))];
        return static_cast<float>(static_cast<int32_t>(r) % 100000) / 1000.0f;
    }
};

struct ParsedSig {
    std::string ret;
    std::vector<std::string> params;
};

ParsedSig parse_sig(const std::string& s) {
    ParsedSig out;
    auto lp = s.find('(');
    auto rp = s.rfind(')');
    if (lp == std::string::npos || rp == std::string::npos || rp < lp) {
        out.ret = "v";
        return out;
    }
    out.ret = s.substr(0, lp);
    std::string body = s.substr(lp + 1, rp - lp - 1);
    std::stringstream ss(body);
    std::string tok;
    while (std::getline(ss, tok, ',')) {
        if (!tok.empty())
            out.params.push_back(tok);
    }
    return out;
}

std::unordered_map<uint32_t, uint32_t> load_function_sizes(const std::string& tsv_path) {
    std::unordered_map<uint32_t, uint32_t> sizes;
    std::ifstream in(tsv_path);
    std::string line;
    std::getline(in, line); // header
    while (std::getline(in, line)) {
        if (line.empty())
            continue;
        auto t1 = line.find('\t');
        if (t1 == std::string::npos)
            continue;
        auto t2 = line.find('\t', t1 + 1);
        uint32_t addr = static_cast<uint32_t>(std::stoul(line.substr(0, t1), nullptr, 16));
        uint32_t sz = static_cast<uint32_t>(
            std::stoul(line.substr(t1 + 1, (t2 == std::string::npos ? line.size() : t2) - t1 - 1)));
        sizes[addr] = sz;
    }
    return sizes;
}

struct CandCallEvent {
    uint32_t target = 0;
    uint32_t gpr[8] = {};
    double fpr[8] = {};
    std::string str_arg[8];
    uint8_t num_gpr = 0;
    uint8_t num_fpr = 0;
    bool is_tail = false;
};

struct MockContext {
    uint64_t iter_seed = 0;
    uint32_t iter = 0;
    uint32_t seq = 0;
    uint32_t current_entry = 0;
    uint32_t depth = 0;
    const GuestArena* arena = nullptr;
    const std::unordered_map<uint32_t, BotwThunkFn>* follow_thunks = nullptr;
    std::vector<CandCallEvent> cand_calls;
};

thread_local MockContext* g_mock = nullptr;

void compute_mock_return(uint64_t iter_seed, uint32_t iter, uint32_t seq, uint32_t target,
                         uint32_t& out_r3, uint32_t& out_r4, double& out_f1) {
    SplitMix64 rng(iter_seed ^ (uint64_t(seq) * 0x9e3779b97f4a7c15ull) ^ (uint64_t(target) << 17));
    uint32_t pick = rng.u32();
    // On iter % 13 == 0 or iter % 5 == 0, bias pointer/count mocks toward valid heap pointers
    // so chains of virtual/dynamic-param/getComponent lookups stay non-faulting across all calls.
    if (((iter % 13u) == 0 || (iter % 5u) == 0) && iter > 0) {
        switch (pick & 7u) {
        case 0:
            out_r3 = 0u;
            break;
        case 1:
            out_r3 = 1u;
            break;
        default:
            out_r3 = GuestArena::HEAP_BASE + ((rng.u32() & 0x3FFu) << 4);
            break;
        }
        out_r4 = rng.u32();
        out_f1 = static_cast<double>(rng.f32_nice());
        return;
    }
    // Mix zero, 1, small positive counts, valid heap pointers, -1, and full-entropy negative ints
    // so callers' branches and signed count loops get covered without billion-iteration hangs.
    switch (pick & 7u) {
    case 0:
    case 1:
        out_r3 = 0u;
        break;
    case 2:
    case 3:
        out_r3 = 1u;
        break;
    case 4:
        out_r3 = 2u + (rng.u32() & 3u);
        break;
    case 5:
        out_r3 = GuestArena::HEAP_BASE + ((rng.u32() & 0x1FFu) << 4);
        break;
    case 6:
        out_r3 = 0xFFFFFFFFu;
        break;
    default:
        out_r3 = 0x80000000u | rng.u32();
        break;
    }
    out_r4 = rng.u32();
    out_f1 = static_cast<double>(rng.f32_nice());
}

bool read_bounded_cstr_cand(const GuestArena& arena, uint32_t addr, std::string& out) {
    if (addr < 0x10000000u || addr >= 0xF0000000u)
        return false;
    out.clear();
    for (uint32_t i = 0; i < 256u; ++i) {
        if (!arena.is_mapped(addr + i))
            return false;
        uint8_t c = arena.r8(addr + i);
        if (c == 0)
            return true;
        if (c < 0x20u || c > 0x7Eu)
            return false;
        out.push_back(static_cast<char>(c));
    }
    return false;
}

void capture_cand_arg_string(const GuestArena& arena, uint32_t ptr, std::string& out) {
    if (ptr >= GuestArena::STACK_BASE && ptr + 8u <= GuestArena::STACK_INIT_SP &&
        arena.is_mapped(ptr) && arena.is_mapped(ptr + 7u)) {
        uint32_t w0 = arena.r32(ptr);
        uint32_t w1 = arena.r32(ptr + 4u);
        if (w1 == 0x10263910u && read_bounded_cstr_cand(arena, w0, out)) {
            out = "SS:" + out;
            return;
        }
        if (read_bounded_cstr_cand(arena, ptr, out)) {
            out = "CS:" + out;
            return;
        }
    } else if ((ptr >= 0x10000000u && ptr < 0x10800000u) ||
               (ptr >= GuestArena::STRPOOL_BASE && ptr < GuestArena::STACK_BASE)) {
        if (read_bounded_cstr_cand(arena, ptr, out)) {
            out = "CS:" + out;
            return;
        }
    }
    out.clear();
}

void cand_external_handler(uint32_t target, BotwCallArgs* args, bool is_tail) {
    if (!g_mock || !args)
        return;
    target &= ~3u;
    if (g_mock->follow_thunks && target != g_mock->current_entry && g_mock->depth < 16) {
        auto it = g_mock->follow_thunks->find(target);
        if (it != g_mock->follow_thunks->end()) {
            ++g_mock->depth;
            it->second(args);
            --g_mock->depth;
            return;
        }
    }
    CandCallEvent ev;
    ev.target = target;
    ev.is_tail = is_tail;
    ev.num_gpr = args->num_gpr;
    ev.num_fpr = args->num_fpr;
    for (int i = 0; i < 8; ++i) {
        ev.gpr[i] = args->gpr[i];
        ev.fpr[i] = args->fpr[i];
        if (g_mock->arena && i < ev.num_gpr) {
            capture_cand_arg_string(*g_mock->arena, ev.gpr[i], ev.str_arg[i]);
        }
    }
    g_mock->cand_calls.push_back(std::move(ev));
    compute_mock_return(g_mock->iter_seed, g_mock->iter, g_mock->seq++, target, args->ret_r3,
                        args->ret_r4, args->ret_f1);
}

std::string json_escape(const std::string& s) {
    std::string o;
    for (char c : s) {
        if (c == '"' || c == '\\')
            o += '\\';
        if (c == '\n')
            o += "\\n";
        else
            o += c;
    }
    return o;
}

bool float_eq(float a, float b, uint32_t allow_ulp) {
    if (std::isnan(a) && std::isnan(b))
        return true;
    uint32_t ua, ub;
    std::memcpy(&ua, &a, 4);
    std::memcpy(&ub, &b, 4);
    if (ua == ub)
        return true;
    if (allow_ulp == 0)
        return false;
    int32_t ia =
        (ua & 0x80000000u) ? static_cast<int32_t>(0x80000000u - ua) : static_cast<int32_t>(ua);
    int32_t ib =
        (ub & 0x80000000u) ? static_cast<int32_t>(0x80000000u - ub) : static_cast<int32_t>(ub);
    return static_cast<uint32_t>(std::abs(ia - ib)) <= allow_ulp;
}

bool double_eq(double a, double b, uint32_t allow_ulp) {
    if (std::isnan(a) && std::isnan(b))
        return true;
    uint64_t ua, ub;
    std::memcpy(&ua, &a, 8);
    std::memcpy(&ub, &b, 8);
    if (ua == ub)
        return true;
    if (allow_ulp == 0)
        return false;
    int64_t ia = (ua & 0x8000000000000000ull) ? static_cast<int64_t>(0x8000000000000000ull - ua)
                                              : static_cast<int64_t>(ua);
    int64_t ib = (ub & 0x8000000000000000ull) ? static_cast<int64_t>(0x8000000000000000ull - ub)
                                              : static_cast<int64_t>(ub);
    uint64_t diff = (ia > ib) ? uint64_t(ia - ib) : uint64_t(ib - ia);
    return diff <= allow_ulp;
}

void fill_heap_seed(std::vector<uint8_t>& buf, SplitMix64& rng, uint32_t iter,
                    const std::vector<uint32_t>& const_hints,
                    const std::vector<uint32_t>& str_hints) {
    if (iter == 0) {
        std::fill(buf.begin(), buf.end(), 0);
        return;
    }
    if (iter == 1) {
        std::fill(buf.begin(), buf.end(), 0xFF);
        return;
    }
    const size_t ptr_slots = (buf.size() > 512) ? ((buf.size() - 512) / 16) : 1;
    const bool valid_ptr_iter = (iter % 3 == 0) || (iter % 11 == 0) || (iter % 13 == 0);
    const bool all_ptr_iter = (iter % 19 == 0);
    const bool all_small_iter = (iter % 17 == 0);
    const bool str_hint_iter = (!str_hints.empty() && (iter % 23 == 0));
    const bool const_hint_iter = (!const_hints.empty() && (iter % 29 == 0));
    for (size_t i = 0; i < buf.size(); i += 4) {
        uint32_t v;
        if (str_hint_iter) {
            uint32_t r = rng.u32();
            if (i % 16 == 4 || i % 16 == 12) {
                // Keep small/negative counts at +4/+12 so .rodata ptrs (positive s32) don't hang
                // signed-count loops.
                static constexpr uint32_t SAFE_COUNTS[] = {0u, 1u, 2u, 0xFFFFFFFFu};
                v = SAFE_COUNTS[r & 3u];
            } else {
                v = ((r & 3u) == 0) ? 0u : str_hints[(r >> 2) % str_hints.size()];
            }
        } else if (const_hint_iter) {
            uint32_t r = rng.u32();
            if (i % 16 == 0) {
                size_t cur_slot = i / 16;
                if ((r & 3u) == 0 || cur_slot + 1 >= ptr_slots) {
                    v = 0u;
                } else {
                    size_t step = 1u + (r % std::min<size_t>(8u, ptr_slots - cur_slot - 1));
                    v = GuestArena::HEAP_BASE + static_cast<uint32_t>((cur_slot + step) * 16);
                }
            } else if ((r & 3u) == 0) {
                v = 0xFFFFFFFFu;
            } else {
                v = const_hints[(r >> 2) % const_hints.size()];
            }
        } else if (all_ptr_iter) {
            uint32_t r = rng.u32();
            if (i % 16 == 0) {
                // Keep +0 pointers strictly forward-only or null so linked-list walks stay acyclic.
                size_t cur_slot = i / 16;
                if ((r & 3u) == 0 || cur_slot + 1 >= ptr_slots) {
                    v = 0u;
                } else {
                    size_t step = 1u + (r % std::min<size_t>(8u, ptr_slots - cur_slot - 1));
                    v = GuestArena::HEAP_BASE + static_cast<uint32_t>((cur_slot + step) * 16);
                }
            } else {
                v = ((r & 7u) == 0) ? 0u : (GuestArena::HEAP_BASE + ((r >> 3) % ptr_slots) * 16u);
            }
        } else if (all_small_iter) {
            v = rng.u32() & 7u;
        } else if (valid_ptr_iter && i % 16 == 0) {
            // Forward-only or null pointers at +0 so linked-list traversals stay acyclic.
            size_t cur_slot = i / 16;
            uint32_t r = rng.u32();
            if ((r & 3u) == 0 || cur_slot + 1 >= ptr_slots) {
                v = 0u;
            } else {
                size_t step = 1u + (r % std::min<size_t>(8u, ptr_slots - cur_slot - 1));
                v = GuestArena::HEAP_BASE + static_cast<uint32_t>((cur_slot + step) * 16);
            }
        } else if (iter % 11 == 0 && i % 16 == 8) {
            // Low-flag state word (e.g. ActionBase flags at +0x0B) so multi-step loops run to end.
            v = rng.u32() & 0xFFFFFF7Fu;
        } else if (iter % 6 == 0 && (i % 16 == 4 || i % 16 == 8)) {
            static constexpr uint32_t SMALL_KEYS[] = {0u, 1u, 2u, 3u};
            v = SMALL_KEYS[rng.u32() & 3u];
        } else if (valid_ptr_iter && (i % 16 == 4 || i % 16 == 12)) {
            // Sprinkle valid aligned interior guest pointers (including +0x0C GHS vptr slots).
            v = GuestArena::HEAP_BASE + ((rng.u32() % ptr_slots) * 16);
        } else if (iter % 7 == 0) {
            // Small signed/unsigned halfwords and offsets to exercise PMFs, indices, and counts.
            static constexpr uint16_t SMALL16[] = {0, 1, 2, 4, 8, 12, 0xFFFFu, 0xFFFCu};
            uint32_t r = rng.u32();
            uint16_t hi = SMALL16[r & 7u];
            uint16_t lo = SMALL16[(r >> 3) & 7u];
            v = (uint32_t(hi) << 16) | lo;
        } else if (iter % 5 == 0) {
            float f = rng.f32_nice();
            std::memcpy(&v, &f, 4);
        } else {
            v = rng.u32();
        }
        v = __builtin_bswap32(v);
        std::memcpy(buf.data() + i, &v, 4);
    }
}

void build_inputs(const ParsedSig& sig, uint32_t iter, SplitMix64& rng, BotwCallArgs& io,
                  uint32_t heap_seed_bytes, const std::vector<uint32_t>& const_hints,
                  const std::vector<uint32_t>& str_hints) {
    static constexpr uint32_t EDGE_INTS[] = {0u,
                                             1u,
                                             2u,
                                             3u,
                                             4u,
                                             7u,
                                             8u,
                                             16u,
                                             32u,
                                             64u,
                                             255u,
                                             256u,
                                             0x7FFFFFFFu,
                                             0x80000000u,
                                             0xFFFFFFFFu,
                                             static_cast<uint32_t>(-1),
                                             static_cast<uint32_t>(-2),
                                             static_cast<uint32_t>(-100)};
    int gi = 0, fi = 0;
    for (size_t idx = 0; idx < sig.params.size(); ++idx) {
        const auto& t = sig.params[idx];
        if (t == "f" || t == "d") {
            if (fi < 8)
                io.fpr[fi++] = static_cast<double>(rng.f32_nice());
        } else if (t == "p") {
            uint32_t ptr;
            if (iter == 2 && idx == 0) {
                ptr = 0u; // Test NULL self/first pointer
            } else if (iter > 2 && iter < 16 && (rng.u32() & 7u) == 0) {
                ptr = 0u;
            } else if (idx > 0 && !str_hints.empty() && (iter % 23 == 0) &&
                       (rng.u32() & 1u) == 0u) {
                ptr = str_hints[rng.u32() % str_hints.size()];
            } else {
                // Distinct non-overlapping regions inside the first 16 KiB of seeded heap
                // so large structs (up to 48+ KiB) have valid backing above every pointer param.
                uint32_t slot = static_cast<uint32_t>((idx * 256u) % (16384u - 256u));
                uint32_t jitter = (iter < 8) ? 0u : ((rng.u32() & 7u) * 16u);
                ptr = GuestArena::HEAP_BASE + slot + jitter;
            }
            if (gi < 8)
                io.gpr[gi++] = ptr;
        } else if (t == "b") {
            if (gi < 8)
                io.gpr[gi++] = (iter == 0) ? 0u : (iter == 1 ? 1u : (rng.u32() & 1u));
        } else if (t == "i64" || t == "u64") {
            if (gi & 1)
                ++gi;
            if (gi + 1 < 8) {
                io.gpr[gi++] = (iter < 18) ? EDGE_INTS[iter] : rng.u32();
                io.gpr[gi++] = rng.u32();
            }
        } else {
            uint32_t v;
            if (iter < 18) {
                v = EDGE_INTS[(iter + idx) % 18];
            } else if (!const_hints.empty() && ((iter % 7) == 0 || (iter % 29) == 0)) {
                v = const_hints[rng.u32() % const_hints.size()];
            } else if ((iter % 6) == 0) {
                v = rng.u32() & 7u;
            } else if ((iter & 3u) == 0) {
                v = EDGE_INTS[(iter + idx + (rng.u32() & 15u)) % 18];
            } else {
                v = rng.u32();
            }
            if (gi < 8)
                io.gpr[gi++] = v;
        }
    }
    io.num_gpr = static_cast<uint8_t>(gi);
    io.num_fpr = static_cast<uint8_t>(fi);
}

bool is_stack_local_ptr(uint32_t addr) {
    return addr >= GuestArena::STACK_BASE && addr < GuestArena::STACK_INIT_SP;
}

// Statically scan a PPC32 function for lis+(addi/ori/load/store) references into writable .bss
// so the fuzzer can seed singleton pointers and static globals on a subset of iterations.
std::vector<uint32_t> collect_bss_refs(const GuestArena& arena, uint32_t entry, uint32_t span_end) {
    std::vector<uint32_t> refs;
    std::unordered_set<uint32_t> seen;
    uint32_t hi_val[32] = {};
    bool hi_valid[32] = {};

    auto add_ref = [&](uint32_t addr, bool expand_obj) {
        uint32_t waddr = addr & ~3u;
        uint32_t count = expand_obj ? 3u : 1u;
        for (uint32_t k = 0; k < count; ++k) {
            uint32_t a = waddr + k * 4u;
            if (refs.size() >= 64u)
                return;
            if (arena.is_zero_writable_global(a) && seen.insert(a).second) {
                refs.push_back(a);
            }
        }
    };

    for (uint32_t pc = entry; pc + 4u <= span_end; pc += 4u) {
        if (!arena.is_mapped(pc))
            break;
        uint32_t w = arena.r32(pc);
        uint32_t op = w >> 26;
        uint32_t rd = (w >> 21) & 31u;
        uint32_t ra = (w >> 16) & 31u;
        int16_t simm = static_cast<int16_t>(w & 0xFFFFu);
        uint32_t uimm = w & 0xFFFFu;

        if (op == 15u && ra == 0u) { // lis rD, simm
            hi_val[rd] = static_cast<uint32_t>(simm) << 16;
            hi_valid[rd] = true;
            continue;
        }
        if (op == 14u && ra != 0u && hi_valid[ra]) { // addi rD, rA, simm
            uint32_t addr = hi_val[ra] + static_cast<uint32_t>(static_cast<int32_t>(simm));
            add_ref(addr, true);
            hi_valid[rd] = false;
            continue;
        }
        if (op == 24u && hi_valid[rd]) { // ori rA, rS, uimm (rd field is rS, ra field is rA)
            uint32_t addr = hi_val[rd] | uimm;
            add_ref(addr, true);
            hi_valid[ra] = false;
            continue;
        }
        if ((op == 32u || op == 33u || op == 34u || op == 40u || op == 42u || op == 48u ||
             op == 50u || op == 36u || op == 38u || op == 44u || op == 52u || op == 54u) &&
            ra != 0u && hi_valid[ra]) {
            uint32_t addr = hi_val[ra] + static_cast<uint32_t>(static_cast<int32_t>(simm));
            add_ref(addr, false);
            if (op == 32u || op == 33u || op == 34u || op == 40u || op == 42u)
                hi_valid[rd] = false;
            continue;
        }
        if (op == 18u && (w & 1u)) { // bl clobbers volatile regs r3..r12
            for (int r = 3; r <= 12; ++r)
                hi_valid[r] = false;
        } else if (op == 14u || op == 15u || op == 31u) {
            hi_valid[rd] = false;
        }
    }
    return refs;
}

struct FunctionHints {
    std::vector<uint32_t> consts;
    std::vector<uint32_t> rodata_strs;
};

// Statically harvest immediate comparison constants (cmpwi/cmplwi/lis+ori) and .rodata C-string
// addresses referenced by the target function so switches, message IDs, magic bytes, and
// string-literal comparisons are exercised during fuzzing.
FunctionHints collect_func_hints(const GuestArena& arena, uint32_t entry, uint32_t span_end) {
    FunctionHints out;
    std::unordered_set<uint32_t> seen_c, seen_s;
    uint32_t hi_val[32] = {};
    bool hi_valid[32] = {};

    auto add_const = [&](uint32_t v) {
        if (out.consts.size() >= 32u)
            return;
        if ((v >= 0x02000000u && v < 0x05000000u) || (v >= 0x10000000u && v < 0x11000000u))
            return;
        if (seen_c.insert(v).second)
            out.consts.push_back(v);
    };
    auto try_add_str = [&](uint32_t addr) {
        if (out.rodata_strs.size() >= 16u)
            return;
        if (addr >= 0x10000000u && addr < 0x10462bc0u && seen_s.find(addr) == seen_s.end()) {
            std::string tmp;
            if (read_bounded_cstr_cand(arena, addr, tmp) && !tmp.empty()) {
                seen_s.insert(addr);
                out.rodata_strs.push_back(addr);
            }
        }
    };

    for (uint32_t pc = entry; pc + 4u <= span_end; pc += 4u) {
        if (!arena.is_mapped(pc))
            break;
        uint32_t w = arena.r32(pc);
        uint32_t op = w >> 26;
        uint32_t rd = (w >> 21) & 31u;
        uint32_t ra = (w >> 16) & 31u;
        int16_t simm = static_cast<int16_t>(w & 0xFFFFu);
        uint32_t uimm = w & 0xFFFFu;

        if (op == 10u) { // cmplwi
            add_const(uimm);
            if (uimm > 0u)
                add_const(uimm - 1u);
            add_const(uimm + 1u);
            continue;
        }
        if (op == 11u) { // cmpwi
            add_const(static_cast<uint32_t>(static_cast<int32_t>(simm)));
            continue;
        }
        if (op == 15u && ra == 0u) { // lis rD, simm
            hi_val[rd] = static_cast<uint32_t>(simm) << 16;
            hi_valid[rd] = true;
            continue;
        }
        if (op == 14u && ra != 0u && hi_valid[ra]) { // addi rD, rA, simm
            uint32_t v = hi_val[ra] + static_cast<uint32_t>(static_cast<int32_t>(simm));
            try_add_str(v);
            add_const(v);
            hi_valid[rd] = false;
            continue;
        }
        if (op == 24u && hi_valid[rd]) { // ori rA, rS, uimm
            uint32_t v = hi_val[rd] | uimm;
            try_add_str(v);
            add_const(v);
            hi_valid[ra] = false;
            continue;
        }
        if (op == 18u && (w & 1u)) {
            for (int r = 3; r <= 12; ++r)
                hi_valid[r] = false;
        } else if (op == 14u || op == 15u || op == 31u) {
            hi_valid[rd] = false;
        }
    }
    return out;
}

} // namespace

int main(int argc, char** argv) {
    std::string rpx_path;
    std::string expected_sha;
    std::string lib_path;
    std::string func_table_path;
    uint32_t filter_addr = 0;
    std::string addrs_file_path;
    uint32_t shard_idx = 0;
    uint32_t shard_count = 1;
    uint32_t override_size = 0;
    uint32_t iters = 2000;
    uint64_t seed = 0xB070208ull;
    uint32_t allow_ulp = 0;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        auto next_val = [&]() -> std::string {
            if (i + 1 >= argc) {
                std::cerr << "missing value for " << arg << "\n";
                std::exit(2);
            }
            return argv[++i];
        };
        if (arg == "--rpx")
            rpx_path = next_val();
        else if (arg == "--sha256")
            expected_sha = next_val();
        else if (arg == "--lib")
            lib_path = next_val();
        else if (arg == "--func-table")
            func_table_path = next_val();
        else if (arg == "--addr")
            filter_addr = static_cast<uint32_t>(std::stoul(next_val(), nullptr, 16));
        else if (arg == "--addrs-file")
            addrs_file_path = next_val();
        else if (arg == "--shard") {
            std::string sv = next_val();
            auto slash = sv.find('/');
            if (slash == std::string::npos) {
                std::cerr << "invalid --shard format, expected K/N\n";
                return 2;
            }
            shard_idx = static_cast<uint32_t>(std::stoul(sv.substr(0, slash), nullptr, 10));
            shard_count = static_cast<uint32_t>(std::stoul(sv.substr(slash + 1), nullptr, 10));
            if (shard_count == 0 || shard_idx >= shard_count) {
                std::cerr << "invalid --shard range\n";
                return 2;
            }
        } else if (arg == "--size")
            override_size = static_cast<uint32_t>(std::stoul(next_val(), nullptr, 0));
        else if (arg == "--iters")
            iters = static_cast<uint32_t>(std::stoul(next_val(), nullptr, 0));
        else if (arg == "--seed")
            seed = std::stoull(next_val(), nullptr, 0);
        else if (arg == "--allow-ulp")
            allow_ulp = static_cast<uint32_t>(std::stoul(next_val(), nullptr, 0));
        else {
            std::cerr << "unknown arg: " << arg << "\n";
            return 2;
        }
    }

    std::unordered_set<uint32_t> filter_addrs;
    if (!addrs_file_path.empty()) {
        std::ifstream af(addrs_file_path);
        std::string line;
        while (std::getline(af, line)) {
            if (line.empty())
                continue;
            filter_addrs.insert(static_cast<uint32_t>(std::stoul(line, nullptr, 16)));
        }
    }

    if (rpx_path.empty() || lib_path.empty()) {
        std::cerr << "usage: diff_runner --rpx PATH --lib CANDIDATE_SO [--func-table TSV] [--addr "
                     "0xADDR] [--iters N]\n";
        return 2;
    }

    RpxImage rpx;
    std::string err;
    if (!load_rpx(rpx_path, rpx, err, expected_sha)) {
        std::cerr << "{\"ok\":false,\"error\":\"" << json_escape(err) << "\"}\n";
        return 1;
    }

    std::unordered_map<uint32_t, uint32_t> func_sizes;
    if (!func_table_path.empty()) {
        func_sizes = load_function_sizes(func_table_path);
    }

    void* handle = dlopen(lib_path.c_str(), RTLD_NOW | RTLD_LOCAL);
    if (!handle) {
        std::cerr << "{\"ok\":false,\"error\":\"dlopen failed: " << json_escape(dlerror())
                  << "\"}\n";
        return 1;
    }

    using BindFn = void (*)(uint8_t*, uint32_t, BotwExternalHandler);
    using GetExportsFn = const BotwExportEntry* (*)(size_t*);
    auto bind_fn = reinterpret_cast<BindFn>(dlsym(handle, "botw_bind_runtime"));
    auto get_exports = reinterpret_cast<GetExportsFn>(dlsym(handle, "botw_get_exports"));
    if (!bind_fn || !get_exports) {
        std::cerr << "{\"ok\":false,\"error\":\"candidate library missing "
                     "botw_bind_runtime/botw_get_exports\"}\n";
        return 1;
    }

    size_t export_count = 0;
    const BotwExportEntry* exports = get_exports(&export_count);
    if (!exports || export_count == 0) {
        std::cerr << "{\"ok\":false,\"error\":\"candidate library exported 0 functions\"}\n";
        return 1;
    }

    GuestArena arena_ppc, arena_cand;
    if (!arena_ppc.init(&rpx, err) || !arena_cand.init(&rpx, err)) {
        std::cerr << "{\"ok\":false,\"error\":\"" << json_escape(err) << "\"}\n";
        return 1;
    }

    constexpr uint32_t HEAP_SEED_BYTES = 65536;
    std::vector<uint8_t> heap_seed(HEAP_SEED_BYTES);
    PPCVM vm;

    // Build follow-spans and thunk maps of all exported functions so callers can invoke
    // already-decompiled C++ callees directly or via botw::abi::call seamlessly.
    std::unordered_map<uint32_t, uint32_t> follow_spans;
    std::unordered_map<uint32_t, BotwThunkFn> follow_thunks;
    for (size_t ei = 0; ei < export_count; ++ei) {
        auto it = func_sizes.find(exports[ei].address);
        if (it != func_sizes.end()) {
            follow_spans[exports[ei].address] = it->second;
            follow_thunks[exports[ei].address] = exports[ei].thunk;
        }
    }

    bool all_passed = true;
    std::cout << "{\"ok\":true,\"results\":[";
    bool first_res = true;

    size_t matched_idx = 0;
    for (size_t ei = 0; ei < export_count; ++ei) {
        const auto& exp = exports[ei];
        if (filter_addr != 0 && exp.address != filter_addr)
            continue;
        if (!filter_addrs.empty() && filter_addrs.find(exp.address) == filter_addrs.end())
            continue;
        if ((matched_idx++ % shard_count) != shard_idx)
            continue;

        auto t0 = std::chrono::steady_clock::now();
        uint32_t fn_size = override_size;
        if (fn_size == 0) {
            auto it = func_sizes.find(exp.address);
            if (it != func_sizes.end())
                fn_size = it->second;
        }
        if (fn_size == 0) {
            if (!first_res)
                std::cout << ",";
            first_res = false;
            std::cout
                << "{\"address\":\"0x" << std::hex << std::setw(8) << std::setfill('0')
                << exp.address << std::dec << "\",\"name\":\"" << json_escape(exp.name)
                << "\",\"passed\":false,\"reason\":\"function size not found in func-table\"}";
            all_passed = false;
            continue;
        }

        ParsedSig sig = parse_sig(exp.signature ? exp.signature : "v()");
        CoverageTracker cov;
        uint32_t total_insns =
            PPCVM::count_reachable_insns(arena_ppc, exp.address, exp.address + fn_size);
        std::vector<uint32_t> bss_refs =
            collect_bss_refs(arena_ppc, exp.address, exp.address + fn_size);
        FunctionHints hints = collect_func_hints(arena_ppc, exp.address, exp.address + fn_size);
        std::vector<std::pair<uint32_t, uint32_t>> bss_writes;
        bss_writes.reserve(bss_refs.size());

        bool fn_ok = true;
        uint32_t passed_iters = 0;
        std::string fail_reason;
        uint32_t fail_iter = 0;

        for (uint32_t it = 0; it < iters; ++it) {
            uint64_t iter_seed =
                seed ^ (uint64_t(exp.address) << 20) ^ (uint64_t(it) * 0x517cc1b727220a95ull);
            SplitMix64 rng(iter_seed);
            fill_heap_seed(heap_seed, rng, it, hints.consts, hints.rodata_strs);

            BotwCallArgs in_args{};
            build_inputs(sig, it, rng, in_args, HEAP_SEED_BYTES, hints.consts, hints.rodata_strs);

            arena_ppc.begin_iteration(heap_seed.data(), HEAP_SEED_BYTES, nullptr, 0);
            arena_cand.begin_iteration(heap_seed.data(), HEAP_SEED_BYTES, nullptr, 0);

            if (!bss_refs.empty() && it >= 2u && (it % 4u) != 0u) {
                bss_writes.clear();
                for (uint32_t baddr : bss_refs) {
                    uint32_t r = rng.u32();
                    uint32_t val = 0u;
                    if ((it % 4u) == 1u || (it % 4u) == 2u) {
                        val = ((r & 7u) == 0u)
                                  ? 0u
                                  : (GuestArena::HEAP_BASE + ((r >> 3) & 0x3FFu) * 16u);
                    } else {
                        static constexpr uint32_t SCALARS[] = {0u, 1u, 2u, 0xFFu};
                        if ((r & 1u) == 0u)
                            val = SCALARS[(r >> 1) & 3u];
                        else
                            val = GuestArena::HEAP_BASE + ((r >> 3) & 0x3FFu) * 16u;
                    }
                    bss_writes.emplace_back(baddr, val);
                }
                arena_ppc.seed_bss_words(bss_writes);
                arena_cand.seed_bss_words(bss_writes);
            }

            // 1. Run PPC Oracle
            PPCState ppc_st{};
            ppc_st.r[1] = GuestArena::STACK_INIT_SP;
            for (int k = 0; k < 8; ++k) {
                ppc_st.r[3 + k] = in_args.gpr[k];
                ppc_st.f[1 + k] = in_args.fpr[k];
                ppc_st.ps1[1 + k] = in_args.fpr[k];
            }
            uint32_t ppc_call_seq = 0;
            VMResult ppc_res = vm.run(
                arena_ppc, ppc_st, exp.address, exp.address + fn_size,
                [&](uint32_t target, bool /*is_tail*/, PPCState& st) {
                    uint32_t r3 = 0, r4 = 0;
                    double f1 = 0.0;
                    compute_mock_return(iter_seed, it, ppc_call_seq++, target, r3, r4, f1);
                    st.r[3] = r3;
                    st.r[4] = r4;
                    st.f[1] = f1;
                    st.ps1[1] = f1;
                },
                &cov, 600000, &follow_spans);

            if (ppc_res.unsupported_insn || ppc_res.timed_out) {
                fn_ok = false;
                fail_iter = it;
                std::ostringstream oss;
                oss << "ppc oracle error: " << ppc_res.error << " at pc=0x" << std::hex
                    << ppc_res.bad_pc << " word=0x" << ppc_res.bad_word;
                fail_reason = oss.str();
                break;
            }

            // 2. Run Candidate C++
            MockContext mctx;
            mctx.iter_seed = iter_seed;
            mctx.iter = it;
            mctx.current_entry = exp.address;
            mctx.arena = &arena_cand;
            mctx.follow_thunks = &follow_thunks;
            g_mock = &mctx;
            bind_fn(arena_cand.base(), GuestArena::STACK_INIT_SP, &cand_external_handler);

            BotwCallArgs cand_io = in_args;
            uint32_t cand_fault_addr = 0;
            bool cand_ok = arena_cand.run_guarded([&]() { exp.thunk(&cand_io); }, cand_fault_addr);
            g_mock = nullptr;

            // 3. Compare Fault Parity
            if (ppc_res.faulted != (!cand_ok)) {
                fn_ok = false;
                fail_iter = it;
                std::ostringstream oss;
                oss << "fault parity mismatch: ppc_fault=" << (ppc_res.faulted ? "true" : "false")
                    << " (addr=0x" << std::hex << ppc_res.fault_addr << " pc=0x" << ppc_st.pc
                    << ") cand_fault=" << (!cand_ok ? "true" : "false") << " (0x" << cand_fault_addr
                    << ")";
                fail_reason = oss.str();
                break;
            }
            if (ppc_res.faulted) {
                ++passed_iters;
                continue; // Both faulted on bad pointer input (e.g. NULL deref).
            }

            // 4. Compare External Calls
            if (ppc_res.calls.size() != mctx.cand_calls.size()) {
                fn_ok = false;
                fail_iter = it;
                std::ostringstream oss;
                oss << "call count mismatch: ppc=" << ppc_res.calls.size()
                    << " cand=" << mctx.cand_calls.size();
                if (!ppc_res.calls.empty())
                    oss << " first_ppc=0x" << std::hex << ppc_res.calls[0].target;
                if (!mctx.cand_calls.empty())
                    oss << " first_cand=0x" << std::hex << mctx.cand_calls[0].target;
                fail_reason = oss.str();
                break;
            }
            for (size_t ci = 0; ci < mctx.cand_calls.size(); ++ci) {
                const auto& pa = ppc_res.calls[ci];
                const auto& cb = mctx.cand_calls[ci];
                if (pa.target != cb.target) {
                    fn_ok = false;
                    fail_iter = it;
                    std::ostringstream oss;
                    oss << "call[" << ci << "] target mismatch: ppc=0x" << std::hex << pa.target
                        << " cand=0x" << cb.target;
                    fail_reason = oss.str();
                    break;
                }
                for (uint8_t gi = 0; gi < cb.num_gpr && gi < 8; ++gi) {
                    if (pa.gpr[gi] != cb.gpr[gi]) {
                        // Match captured SafeString or C-string literals by content rather than
                        // raw stack/.rodata address so C++ code can use real string literals.
                        if (!pa.str_arg[gi].empty() && pa.str_arg[gi] == cb.str_arg[gi]) {
                            continue;
                        }
                        if (is_stack_local_ptr(pa.gpr[gi]) && is_stack_local_ptr(cb.gpr[gi]) &&
                            pa.str_arg[gi].empty() && cb.str_arg[gi].empty()) {
                            continue;
                        }
                        fn_ok = false;
                        fail_iter = it;
                        std::ostringstream oss;
                        oss << "call[" << ci << "] r" << (3 + gi) << " mismatch: ppc=0x" << std::hex
                            << pa.gpr[gi];
                        if (!pa.str_arg[gi].empty())
                            oss << " (" << pa.str_arg[gi] << ")";
                        oss << " cand=0x" << cb.gpr[gi];
                        if (!cb.str_arg[gi].empty())
                            oss << " (" << cb.str_arg[gi] << ")";
                        fail_reason = oss.str();
                        break;
                    }
                }
                if (!fn_ok)
                    break;
                for (uint8_t fi = 0; fi < cb.num_fpr && fi < 8; ++fi) {
                    if (!double_eq(pa.fpr[fi], cb.fpr[fi], allow_ulp)) {
                        fn_ok = false;
                        fail_iter = it;
                        std::ostringstream oss;
                        oss << "call[" << ci << "] f" << (1 + fi) << " mismatch: ppc=" << pa.fpr[fi]
                            << " cand=" << cb.fpr[fi];
                        fail_reason = oss.str();
                        break;
                    }
                }
                if (!fn_ok)
                    break;
            }
            if (!fn_ok)
                break;

            // 5. Compare Return Value
            if (sig.ret == "b") {
                bool a = ppc_st.r[3] != 0;
                bool b = cand_io.ret_r3 != 0;
                if (a != b) {
                    fn_ok = false;
                    fail_iter = it;
                    fail_reason = "bool return mismatch";
                    break;
                }
            } else if (sig.ret == "i" || sig.ret == "u" || sig.ret == "p") {
                if (ppc_st.r[3] != cand_io.ret_r3) {
                    fn_ok = false;
                    fail_iter = it;
                    std::ostringstream oss;
                    oss << "r3 return mismatch: ppc=0x" << std::hex << ppc_st.r[3] << " cand=0x"
                        << cand_io.ret_r3;
                    fail_reason = oss.str();
                    break;
                }
            } else if (sig.ret == "i64" || sig.ret == "u64") {
                if (ppc_st.r[3] != cand_io.ret_r3 || ppc_st.r[4] != cand_io.ret_r4) {
                    fn_ok = false;
                    fail_iter = it;
                    std::ostringstream oss;
                    oss << "r3:r4 return mismatch: ppc=0x" << std::hex << ppc_st.r[3] << ":"
                        << ppc_st.r[4] << " cand=0x" << cand_io.ret_r3 << ":" << cand_io.ret_r4;
                    fail_reason = oss.str();
                    break;
                }
            } else if (sig.ret == "f") {
                if (!float_eq(static_cast<float>(ppc_st.f[1]), static_cast<float>(cand_io.ret_f1),
                              allow_ulp)) {
                    fn_ok = false;
                    fail_iter = it;
                    std::ostringstream oss;
                    oss << "f1 (f32) return mismatch: ppc=" << static_cast<float>(ppc_st.f[1])
                        << " cand=" << static_cast<float>(cand_io.ret_f1);
                    fail_reason = oss.str();
                    break;
                }
            } else if (sig.ret == "d") {
                if (!double_eq(ppc_st.f[1], cand_io.ret_f1, allow_ulp)) {
                    fn_ok = false;
                    fail_iter = it;
                    std::ostringstream oss;
                    oss << "f1 (f64) return mismatch: ppc=" << ppc_st.f[1]
                        << " cand=" << cand_io.ret_f1;
                    fail_reason = oss.str();
                    break;
                }
            }

            // 6. Compare Dirty Guest Memory Byte-for-Byte (allowing equivalent C-string literal
            // pointers in .rodata vs candidate string pool when their NUL-terminated contents
            // match)
            auto raw_diffs = GuestArena::diff_dirty(arena_ppc, arena_cand, 256);
            std::vector<MemDiff> diffs;
            for (const auto& d : raw_diffs) {
                uint32_t waddr = d.addr & ~3u;
                if (arena_ppc.is_mapped(waddr) && arena_cand.is_mapped(waddr)) {
                    uint32_t wp = arena_ppc.r32(waddr);
                    uint32_t wc = arena_cand.r32(waddr);
                    if (wp >= 0x10000000u && wp < 0x10800000u && wc >= GuestArena::STRPOOL_BASE &&
                        wc < GuestArena::STACK_BASE) {
                        std::string sp, sc;
                        if (read_bounded_cstr_cand(arena_ppc, wp, sp) &&
                            read_bounded_cstr_cand(arena_cand, wc, sc) && sp == sc) {
                            continue;
                        }
                    }
                }
                diffs.push_back(d);
            }
            if (!diffs.empty()) {
                fn_ok = false;
                fail_iter = it;
                std::ostringstream oss;
                oss << "memory mismatch at 0x" << std::hex << diffs[0].addr << ": ppc=0x"
                    << int(diffs[0].expected) << " cand=0x" << int(diffs[0].actual) << " ("
                    << std::dec << diffs.size() << "+ bytes differ)";
                fail_reason = oss.str();
                break;
            }
            ++passed_iters;
        }

        arena_ppc.end_iteration();
        arena_cand.end_iteration();

        auto t1 = std::chrono::steady_clock::now();
        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        double insn_cov =
            total_insns ? (double(cov.executed_pcs.size()) / double(total_insns)) : 0.0;

        if (!fn_ok)
            all_passed = false;
        if (!first_res)
            std::cout << ",";
        first_res = false;
        std::cout << "{\"address\":\"0x" << std::hex << std::setw(8) << std::setfill('0')
                  << exp.address << std::dec << "\",\"name\":\"" << json_escape(exp.name)
                  << "\",\"signature\":\"" << json_escape(exp.signature ? exp.signature : "")
                  << "\",\"size\":" << fn_size << ",\"passed\":" << (fn_ok ? "true" : "false")
                  << ",\"iters_passed\":" << passed_iters << ",\"iters_total\":" << iters
                  << ",\"insns_covered\":" << cov.executed_pcs.size()
                  << ",\"insns_total\":" << total_insns << ",\"coverage\":" << std::fixed
                  << std::setprecision(4) << insn_cov << ",\"elapsed_ms\":" << std::setprecision(2)
                  << ms;
        if (!fn_ok) {
            std::cout << ",\"fail_iter\":" << fail_iter << ",\"reason\":\""
                      << json_escape(fail_reason) << "\"";
        }
        std::cout << "}";
    }
    std::cout << "]}\n";

    dlclose(handle);
    return all_passed ? 0 : 1;
}
