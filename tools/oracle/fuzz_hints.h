#pragma once

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <deque>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "guest_arena.h"

namespace botw::oracle {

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

inline bool read_bounded_cstr(const GuestArena& arena, uint32_t addr, std::string& out) {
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

inline void compute_mock_return(uint64_t iter_seed, uint32_t iter, uint32_t seq, uint32_t target,
                                const std::vector<uint32_t>* const_hints,
                                const std::vector<uint32_t>* str_hints, uint32_t& out_r3,
                                uint32_t& out_r4, double& out_f1,
                                const std::vector<uint32_t>* switch_hints = nullptr) {
    SplitMix64 rng(iter_seed ^ (uint64_t(seq) * 0x9e3779b97f4a7c15ull) ^ (uint64_t(target) << 17));
    uint32_t pick = rng.u32();
    if (switch_hints && !switch_hints->empty() && ((iter & 7u) == 3u) && iter > 0) {
        switch (pick & 7u) {
        case 0:
            out_r3 = 0u;
            break;
        case 1:
        case 2:
        case 3:
            out_r3 = (*switch_hints)[((iter >> 3) + (rng.u32() & 3u)) % switch_hints->size()];
            break;
        default:
            out_r3 = GuestArena::HEAP_BASE + ((rng.u32() & 0x3FFu) << 4);
            break;
        }
        out_r4 = rng.u32();
        out_f1 = static_cast<double>(rng.f32_nice());
        return;
    }
    // On msg_const_iter (iter % 31), mix valid heap pointers (for reference-returning calls like
    // Message::getType()) with harvested scalar constants (for value-returning enum/ID getters).
    if (const_hints && !const_hints->empty() && (iter % 31u) == 0 && iter > 0) {
        switch (pick & 7u) {
        case 0:
            out_r3 = 0u;
            break;
        case 1:
            out_r3 = 1u;
            break;
        case 2:
        case 3:
            out_r3 = (*const_hints)[rng.u32() % const_hints->size()];
            break;
        default:
            out_r3 = GuestArena::HEAP_BASE + ((rng.u32() & 0x3FFu) << 4);
            break;
        }
        out_r4 = rng.u32();
        out_f1 = static_cast<double>(rng.f32_nice());
        return;
    }
    const bool str_hint_iter = str_hints && !str_hints->empty() &&
                               ((iter % 23u) == 0 || (str_hints->size() > 32u && (iter % 7u) == 0));
    // On iter % 13 == 0, iter % 5 == 0, or str_hint_iter, bias pointer/count mocks toward valid
    // heap pointers so chains of virtual/dynamic-param/getComponent/SafeString* lookups stay
    // non-faulting across all calls.
    if (((iter % 13u) == 0 || (iter % 5u) == 0 || str_hint_iter) && iter > 0) {
        switch (pick & 7u) {
        case 0:
            out_r3 = 0u;
            break;
        case 1:
            out_r3 = str_hint_iter ? 0u : 1u;
            break;
        case 2:
            out_r3 = str_hint_iter ? 0u : (GuestArena::HEAP_BASE + ((rng.u32() & 0x3FFu) << 4));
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

inline void fill_heap_seed(std::vector<uint8_t>& buf, SplitMix64& rng, uint32_t iter,
                           const std::vector<uint32_t>& const_hints,
                           const std::vector<uint32_t>& str_hints,
                           const std::vector<uint32_t>* switch_hints = nullptr) {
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
    const bool large_str_table = (str_hints.size() > 32u);
    const bool str_hint_iter =
        (!str_hints.empty() && ((iter % 23 == 0) || (large_str_table && (iter % 7 == 0))));
    const bool const_hint_iter = (!const_hints.empty() && (iter % 29 == 0));
    const bool ptr_const_iter = (!const_hints.empty() && (iter % 13 == 0));
    const bool msg_const_iter = (!const_hints.empty() && (iter % 31 == 0));
    const bool switch_hint_iter =
        (switch_hints && !switch_hints->empty() && (((iter & 7u) == 3u) || ((iter & 7u) == 7u)));
    const uint32_t switch_sweep_val =
        switch_hint_iter ? (*switch_hints)[(iter >> 2) % switch_hints->size()] : 0u;
    const bool switch_ptr_even = ((iter >> 2) & 1u) == 0u;
    const size_t str_base_idx =
        str_hint_iter
            ? ((large_str_table ? (iter / 7u + iter / 23u) : (iter / 23u)) % str_hints.size())
            : 0u;
    for (size_t i = 0; i < buf.size(); i += 4) {
        uint32_t v;
        if (str_hint_iter) {
            uint32_t r = rng.u32();
            if (i % 16 == 4) {
                // Place a valid heap pointer at +4 so sead::SafeString::mVtable (+4) stays
                // non-faulting on assureTerminationImpl_() while remaining negative as s32
                // (HEAP_BASE = 0x88000000) so signed-count loops exit immediately.
                v = GuestArena::HEAP_BASE + ((r >> 2) % ptr_slots) * 16u;
            } else if (i % 16 == 12) {
                // Keep small/negative counts at +12 so .rodata ptrs (positive s32) don't hang
                // signed-count loops.
                static constexpr uint32_t SAFE_COUNTS[] = {0u, 1u, 2u, 0xFFFFFFFFu};
                v = SAFE_COUNTS[r & 3u];
            } else if (i % 16 == 0) {
                size_t slot_idx = (str_base_idx + (i / 16u)) % str_hints.size();
                v = ((r & 7u) == 0) ? 0u : str_hints[slot_idx];
            } else {
                size_t slot_idx = (str_base_idx + (r >> 2)) % str_hints.size();
                v = ((r & 3u) == 0) ? 0u : str_hints[slot_idx];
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
        } else if (ptr_const_iter) {
            uint32_t r = rng.u32();
            if (i % 16 == 0) {
                size_t cur_slot = i / 16;
                if ((r & 1u) == 0 && cur_slot + 1 < ptr_slots) {
                    size_t step = 1u + ((r >> 1) % std::min<size_t>(8u, ptr_slots - cur_slot - 1));
                    v = GuestArena::HEAP_BASE + static_cast<uint32_t>((cur_slot + step) * 16);
                } else {
                    size_t cidx = ((iter / 13u) + (r >> 1)) % const_hints.size();
                    v = const_hints[cidx];
                }
            } else if (i % 16 == 4 || i % 16 == 8) {
                if ((r & 7u) != 0) {
                    v = GuestArena::HEAP_BASE + ((r >> 3) % ptr_slots) * 16u;
                } else {
                    size_t cidx = ((iter / 13u) + (r >> 3)) % const_hints.size();
                    v = const_hints[cidx];
                }
            } else if ((r & 3u) == 0) {
                v = 0xFFFFFFFFu;
            } else {
                v = const_hints[(r >> 2) % const_hints.size()];
            }
        } else if (msg_const_iter) {
            uint32_t r = rng.u32();
            if (i % 16 == 4 || i % 16 == 12) {
                // Keep safe small/negative counts at +4/+12 so loops never hang.
                static constexpr uint32_t SAFE_COUNTS[] = {0u, 1u, 2u, 0xFFFFFFFFu};
                v = SAFE_COUNTS[r & 3u];
            } else if (i % 16 == 0) {
                // Mix acyclic forward heap pointers (so vtable loads at +0 like msg->getType()
                // stay non-faulting) with harvested scalar constants (for *msg.getType() at +0).
                size_t cur_slot = i / 16;
                if ((r & 1u) == 0u && cur_slot + 1 < ptr_slots) {
                    size_t step = 1u + ((r >> 1) % std::min<size_t>(8u, ptr_slots - cur_slot - 1));
                    v = GuestArena::HEAP_BASE + static_cast<uint32_t>((cur_slot + step) * 16);
                } else {
                    size_t cidx = ((iter / 31u) + (r >> 1)) % const_hints.size();
                    v = const_hints[cidx];
                }
            } else {
                size_t cidx = ((iter / 31u) + (r >> 2)) % const_hints.size();
                v = ((r & 3u) == 0u) ? 0xFFFFFFFFu : const_hints[cidx];
            }
        } else if (switch_hint_iter) {
            uint32_t r = rng.u32();
            const bool is_even_word = ((i >> 2) & 1u) == 0u;
            if (i % 16 == 0) {
                size_t cur_slot = i / 16;
                if ((r & 1u) == 0u && cur_slot + 1 < ptr_slots) {
                    size_t step = 1u + ((r >> 1) % std::min<size_t>(8u, ptr_slots - cur_slot - 1));
                    v = GuestArena::HEAP_BASE + static_cast<uint32_t>((cur_slot + step) * 16);
                } else {
                    v = ((r & 3u) == 1u) ? switch_sweep_val
                                         : (*switch_hints)[(r >> 2) % switch_hints->size()];
                }
            } else if (is_even_word == switch_ptr_even && (r & 3u) != 0u) {
                v = GuestArena::HEAP_BASE + ((r >> 2) % ptr_slots) * 16u;
            } else if ((r & 3u) == 0u) {
                v = (*switch_hints)[(r >> 2) % switch_hints->size()];
            } else {
                v = switch_sweep_val;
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

struct FunctionHints {
    std::vector<uint32_t> consts;
    std::vector<uint32_t> rodata_strs;
    std::vector<uint32_t> switch_vals;
};

// Statically harvest immediate comparison constants (cmpwi/cmplwi/lis+ori), switch-table bounds
// (cmplwi rX, N before bctr), and .rodata C-string addresses referenced by the target function so
// switches, message IDs, magic bytes, and string-literal comparisons are exercised during fuzzing.
inline FunctionHints collect_func_hints(const GuestArena& arena, uint32_t entry,
                                        uint32_t span_end) {
    FunctionHints out;
    std::unordered_set<uint32_t> seen_c, seen_s, seen_sw;
    uint32_t hi_val[32] = {};
    bool hi_valid[32] = {};
    uint8_t rshift[32] = {};
    int32_t add_offset[32] = {};
    bool add_offset_valid[32] = {};

    auto add_switch_val = [&](uint32_t v) {
        if (out.switch_vals.size() >= 192u)
            return;
        if (seen_sw.insert(v).second)
            out.switch_vals.push_back(v);
    };
    auto has_nearby_bctr = [&](uint32_t start_pc) {
        for (uint32_t look = start_pc + 4u, n = 0u; look + 4u <= span_end && n < 16u;
             look += 4u, ++n) {
            if (!arena.is_mapped(look))
                break;
            uint32_t lw = arena.r32(look);
            if (lw == 0x4E800020u) // blr
                break;
            // bcctr (op=19, xo=528, LK=0) — includes unconditional bctr (0x4E800420)
            if ((lw >> 26) == 19u && ((lw >> 1) & 0x3FFu) == 528u && (lw & 1u) == 0u)
                return true;
        }
        return false;
    };

    auto add_const_unchecked = [&](uint32_t v) {
        if (out.consts.size() >= 96u)
            return;
        if (seen_c.insert(v).second)
            out.consts.push_back(v);
    };
    auto add_const = [&](uint32_t v) {
        if (out.consts.size() >= 96u)
            return;
        // Skip .rodata/.data/.bss pointers and general .text addresses, while preserving
        // MessageType-shaped constants (0x020000xx..0x040000xx) whose bits 16..23 are zero.
        if ((v >= 0x02000000u && v < 0x05000000u && (v & 0x00FF0000u) != 0u) ||
            (v >= 0x10000000u && v < 0x11000000u))
            return;
        if (seen_c.insert(v).second)
            out.consts.push_back(v);
    };
    auto try_add_str = [&](uint32_t addr) {
        if (out.rodata_strs.size() >= 256u)
            return;
        if (addr >= 0x10000000u && addr < 0x10462bc0u && seen_s.find(addr) == seen_s.end()) {
            std::string tmp;
            if (read_bounded_cstr(arena, addr, tmp) && !tmp.empty()) {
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

        if (op == 21u) { // rlwinm rA, rS, sh, mb, me (detect srwi bitfield extraction)
            uint32_t sh = (w >> 11) & 31u;
            uint32_t mb = (w >> 6) & 31u;
            uint32_t me = (w >> 1) & 31u;
            rshift[ra] =
                (sh > 0u && mb == (32u - sh) && me == 31u) ? static_cast<uint8_t>(32u - sh) : 0u;
            hi_valid[ra] = false;
            continue;
        }
        if (op == 10u) { // cmplwi
            uint8_t sh = rshift[ra];
            const bool is_switch = (uimm > 0u && uimm <= 128u && has_nearby_bctr(pc));
            if (is_switch) {
                int32_t base = add_offset_valid[ra] ? -add_offset[ra] : 0;
                for (uint32_t k = 0u; k <= uimm; ++k) {
                    uint32_t v = static_cast<uint32_t>(base + static_cast<int32_t>(k));
                    add_switch_val(sh > 0u ? (v << sh) : v);
                }
            }
            if (uimm > 0u && uimm <= 32u) {
                for (uint32_t k = 0u; k <= uimm; ++k) {
                    if (sh > 0u)
                        add_const_unchecked(k << sh);
                    else
                        add_const(k);
                }
                if (sh > 0u)
                    add_const_unchecked((uimm + 1u) << sh);
                else
                    add_const(uimm + 1u);
            } else {
                add_const(uimm);
                if (uimm > 0u)
                    add_const(uimm - 1u);
                add_const(uimm + 1u);
            }
            continue;
        }
        if (op == 11u) { // cmpwi
            add_const(static_cast<uint32_t>(static_cast<int32_t>(simm)));
            continue;
        }
        if (op == 15u && ra == 0u) { // lis rD, simm
            hi_val[rd] = static_cast<uint32_t>(simm) << 16;
            hi_valid[rd] = true;
            add_offset_valid[rd] = false;
            continue;
        }
        if (op == 14u && ra != 0u && hi_valid[ra]) { // addi rD, rA, simm
            uint32_t v = hi_val[ra] + static_cast<uint32_t>(static_cast<int32_t>(simm));
            try_add_str(v);
            add_const(v);
            hi_valid[rd] = false;
            add_offset_valid[rd] = false;
            continue;
        }
        if (op == 14u && ra != 0u && !hi_valid[ra]) { // addi rD, rA, simm (e.g. switch base adjust)
            if (simm >= -128 && simm <= 128) {
                add_offset[rd] = simm;
                add_offset_valid[rd] = true;
            } else {
                add_offset_valid[rd] = false;
            }
            hi_valid[rd] = false;
            continue;
        }
        if ((op == 34u || op == 35u) && ra != 0u && hi_valid[ra]) { // lbz/lbzu rD, simm(rA)
            uint32_t v = hi_val[ra] + static_cast<uint32_t>(static_cast<int32_t>(simm));
            try_add_str(v);
            hi_valid[rd] = false;
            if (op == 35u)
                hi_valid[ra] = false;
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
            for (int r = 3; r <= 12; ++r) {
                hi_valid[r] = false;
                add_offset_valid[r] = false;
            }
        } else if (op == 14u || op == 15u || op == 31u || op == 32u || op == 34u || op == 40u ||
                   op == 42u) {
            hi_valid[rd] = false;
            add_offset_valid[rd] = false;
        }
    }
    return out;
}

// Statically scan a PPC32 function (and up to max_depth levels of followed exported callees) for
// lis+(addi/ori/load/store) references into zero-initialized writable .bss so the fuzzer can seed
// singleton pointers and static globals on a subset of iterations.
inline std::vector<uint32_t>
collect_bss_refs(const GuestArena& arena, uint32_t entry, uint32_t span_end,
                 const std::unordered_map<uint32_t, uint32_t>* follow_spans = nullptr,
                 uint32_t max_depth = 3u) {
    std::vector<uint32_t> refs;
    std::unordered_set<uint32_t> seen;
    std::unordered_set<uint32_t> visited_fns;

    auto add_ref = [&](uint32_t addr, bool expand_obj) {
        uint32_t waddr = addr & ~3u;
        uint32_t count = expand_obj ? 3u : 1u;
        for (uint32_t k = 0; k < count; ++k) {
            uint32_t a = waddr + k * 4u;
            if (refs.size() >= 128u)
                return;
            if (arena.is_zero_writable_global(a) && seen.insert(a).second) {
                refs.push_back(a);
            }
        }
    };

    struct ScanItem {
        uint32_t entry;
        uint32_t end;
        uint32_t depth;
    };
    std::deque<ScanItem> worklist;
    visited_fns.insert(entry);
    worklist.push_back({entry, span_end, 0u});

    while (!worklist.empty() && refs.size() < 128u) {
        ScanItem item = worklist.front();
        worklist.pop_front();

        uint32_t hi_val[32] = {};
        bool hi_valid[32] = {};

        for (uint32_t pc = item.entry; pc + 4u <= item.end; pc += 4u) {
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
            if (op == 18u) { // b / bl / ba / bla
                int32_t li = static_cast<int32_t>(w & 0x03FFFFFCu);
                if (li & 0x02000000)
                    li |= static_cast<int32_t>(0xFC000000u);
                uint32_t target =
                    (w & 2u) ? static_cast<uint32_t>(li) : (pc + static_cast<uint32_t>(li));
                if (follow_spans && item.depth < max_depth &&
                    ((w & 1u) != 0u || target < item.entry || target >= item.end)) {
                    auto it = follow_spans->find(target);
                    if (it != follow_spans->end() && it->second > 0u &&
                        visited_fns.insert(target).second) {
                        worklist.push_back({target, target + it->second, item.depth + 1u});
                    }
                }
                if (w & 1u) { // bl clobbers volatile regs r3..r12
                    for (int r = 3; r <= 12; ++r)
                        hi_valid[r] = false;
                }
            } else if (op == 14u || op == 15u || op == 31u) {
                hi_valid[rd] = false;
            }
        }
    }
    return refs;
}

} // namespace botw::oracle
