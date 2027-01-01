#include "ppc_vm.h"

#include "allocation_input.h"

#include "botw/float_bits.h"

#include <cmath>
#include <cstring>
#include <limits>
#include <sstream>

namespace botw::oracle {

namespace {

inline int32_t sext16(uint32_t v) {
    return static_cast<int32_t>(static_cast<int16_t>(v & 0xFFFFu));
}

inline int32_t sext26(uint32_t v) {
    v &= 0x03FFFFFFu;
    if (v & 0x02000000u)
        v |= 0xFC000000u;
    return static_cast<int32_t>(v);
}

inline int32_t sext12(uint32_t v) {
    v &= 0xFFFu;
    if (v & 0x800u)
        v |= 0xFFFFF000u;
    return static_cast<int32_t>(v);
}

inline uint32_t rotl32(uint32_t v, uint32_t n) {
    n &= 31u;
    return n ? ((v << n) | (v >> (32u - n))) : v;
}

inline uint32_t ppc_mask(uint32_t mb, uint32_t me) {
    uint32_t m_start = 0xFFFFFFFFu >> mb;
    uint32_t m_end = 0xFFFFFFFFu << (31u - me);
    return (mb <= me) ? (m_start & m_end) : (m_start | m_end);
}

inline bool xer_so(const PPCState& st) { return (st.xer & 0x80000000u) != 0; }
inline bool xer_ca(const PPCState& st) { return (st.xer & 0x20000000u) != 0; }

inline void set_xer_ca(PPCState& st, bool ca) {
    if (ca)
        st.xer |= 0x20000000u;
    else
        st.xer &= ~0x20000000u;
}

inline void set_xer_ov(PPCState& st, bool ov) {
    if (ov) {
        st.xer |= 0xC0000000u; // OV and sticky SO
    } else {
        st.xer &= ~0x40000000u;
    }
}

inline void set_cr_field(PPCState& st, uint32_t crf, uint32_t bits4) {
    uint32_t shift = (7u - crf) * 4u;
    st.cr = (st.cr & ~(0xFu << shift)) | ((bits4 & 0xFu) << shift);
}

inline uint32_t get_cr_bit(const PPCState& st, uint32_t bi) { return (st.cr >> (31u - bi)) & 1u; }

inline void set_cr_bit(PPCState& st, uint32_t bi, uint32_t val) {
    uint32_t mask = 1u << (31u - bi);
    if (val & 1u)
        st.cr |= mask;
    else
        st.cr &= ~mask;
}

inline void set_cr_s(PPCState& st, uint32_t crf, int32_t a, int32_t b) {
    uint32_t bits = xer_so(st) ? 1u : 0u;
    if (a < b)
        bits |= 8u;
    else if (a > b)
        bits |= 4u;
    else
        bits |= 2u;
    set_cr_field(st, crf, bits);
}

inline void set_cr_u(PPCState& st, uint32_t crf, uint32_t a, uint32_t b) {
    uint32_t bits = xer_so(st) ? 1u : 0u;
    if (a < b)
        bits |= 8u;
    else if (a > b)
        bits |= 4u;
    else
        bits |= 2u;
    set_cr_field(st, crf, bits);
}

inline void set_cr_f(PPCState& st, uint32_t crf, double a, double b) {
    uint32_t bits = 0;
    if (std::isnan(a) || std::isnan(b))
        bits = 1u; // FU
    else if (a < b)
        bits = 8u; // FL
    else if (a > b)
        bits = 4u; // FG
    else
        bits = 2u; // FE
    set_cr_field(st, crf, bits);
}

inline void update_cr0(PPCState& st, uint32_t val) {
    set_cr_s(st, 0, static_cast<int32_t>(val), 0);
}

inline double u64_to_f64(uint64_t u) {
    double d;
    std::memcpy(&d, &u, 8);
    return d;
}

inline uint64_t f64_to_u64(double d) {
    uint64_t u;
    std::memcpy(&u, &d, 8);
    return u;
}

inline bool cond_ok(PPCState& st, uint32_t bo, uint32_t bi) {
    bool ctr_ok = true;
    if ((bo & 0x04u) == 0) {
        st.ctr -= 1u;
        ctr_ok = (bo & 0x02u) ? (st.ctr == 0) : (st.ctr != 0);
    }
    bool cr_ok = true;
    if ((bo & 0x10u) == 0) {
        uint32_t bit = get_cr_bit(st, bi);
        cr_ok = (bo & 0x08u) ? (bit != 0) : (bit == 0);
    }
    return ctr_ok && cr_ok;
}

inline double ps_dequantize(const GuestArena& arena, uint32_t addr, uint32_t type, uint32_t scale,
                            uint32_t& stride) {
    double inv_scale = std::ldexp(1.0, -static_cast<int>(scale));
    switch (type) {
    case 0: // float
        stride = 4;
        return f32_bits_to_f64(arena.r32(addr));
    case 4: // u8
        stride = 1;
        return static_cast<double>(arena.r8(addr)) * inv_scale;
    case 5: // u16
        stride = 2;
        return static_cast<double>(arena.r16(addr)) * inv_scale;
    case 6: // s8
        stride = 1;
        return static_cast<double>(static_cast<int8_t>(arena.r8(addr))) * inv_scale;
    case 7: // s16
        stride = 2;
        return static_cast<double>(static_cast<int16_t>(arena.r16(addr))) * inv_scale;
    default:
        stride = 4;
        return f32_bits_to_f64(arena.r32(addr));
    }
}

inline void ps_quantize(GuestArena& arena, uint32_t addr, double val, uint32_t type, uint32_t scale,
                        uint32_t& stride) {
    double scaled = val * std::ldexp(1.0, static_cast<int>(scale));
    switch (type) {
    case 0:
        stride = 4;
        arena.w32(addr, f64_to_f32_bits(val));
        break;
    case 4: {
        stride = 1;
        int64_t v = static_cast<int64_t>(scaled);
        if (v < 0)
            v = 0;
        if (v > 255)
            v = 255;
        arena.w8(addr, static_cast<uint8_t>(v));
        break;
    }
    case 5: {
        stride = 2;
        int64_t v = static_cast<int64_t>(scaled);
        if (v < 0)
            v = 0;
        if (v > 65535)
            v = 65535;
        arena.w16(addr, static_cast<uint16_t>(v));
        break;
    }
    case 6: {
        stride = 1;
        int64_t v = static_cast<int64_t>(scaled);
        if (v < -128)
            v = -128;
        if (v > 127)
            v = 127;
        arena.w8(addr, static_cast<uint8_t>(static_cast<int8_t>(v)));
        break;
    }
    case 7: {
        stride = 2;
        int64_t v = static_cast<int64_t>(scaled);
        if (v < -32768)
            v = -32768;
        if (v > 32767)
            v = 32767;
        arena.w16(addr, static_cast<uint16_t>(static_cast<int16_t>(v)));
        break;
    }
    default:
        stride = 4;
        arena.w32(addr, f64_to_f32_bits(val));
        break;
    }
}

inline int32_t ppc_fctiwz(double d) {
    if (std::isnan(d))
        return static_cast<int32_t>(0x80000000u);
    if (d >= 2147483647.0)
        return 0x7FFFFFFF;
    if (d <= -2147483648.0)
        return static_cast<int32_t>(0x80000000u);
    return static_cast<int32_t>(d);
}

inline int32_t ppc_fctiw(double d) {
    if (std::isnan(d))
        return static_cast<int32_t>(0x80000000u);
    double r = std::nearbyint(d);
    if (r >= 2147483647.0)
        return 0x7FFFFFFF;
    if (r <= -2147483648.0)
        return static_cast<int32_t>(0x80000000u);
    return static_cast<int32_t>(r);
}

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

inline void capture_arg_string(const GuestArena& arena, uint32_t ptr, std::string& out) {
    if (ptr >= GuestArena::STACK_BASE && ptr + 8u <= GuestArena::STACK_INIT_SP &&
        arena.is_mapped(ptr) && arena.is_mapped(ptr + 7u)) {
        uint32_t w0 = arena.r32(ptr);
        uint32_t w1 = arena.r32(ptr + 4u);
        if (w1 == 0x10263910u && read_bounded_cstr(arena, w0, out)) {
            out = "SS:" + out;
            return;
        }
        if (ptr + 12u < GuestArena::STACK_INIT_SP && arena.is_mapped(ptr + 11u)) {
            uint32_t w2 = arena.r32(ptr + 8u);
            if (w0 == ptr + 12u && (w1 & 3u) == 0u && w1 >= 0x10000000u && w1 < 0x10800000u &&
                w2 >= 1u && w2 <= 0x10000u && read_bounded_cstr(arena, w0, out)) {
                out = "SS:" + out;
                return;
            }
        }
        if (read_bounded_cstr(arena, ptr, out) && out.size() >= 2u) {
            out = "CS:" + out;
            return;
        }
    } else if (ptr >= 0x10000000u && ptr < 0x10800000u) {
        if (read_bounded_cstr(arena, ptr, out)) {
            out = "CS:" + out;
            return;
        }
    }
    out.clear();
}

// Size of a Green Hills register save or restore helper at `target`, or 0 for any other code.
//
// Functions that keep many registers save them with a call, and restore them with a tail call into
// shared code. Each register has its own entry point: rN..r31 are at -4 * (32 - N)(r11), and the
// link register is at 4(r11). The helpers do not follow the calling convention, so they have to be
// executed as a part of their caller instead of being mocked.
inline uint32_t register_helper_size(const GuestArena& arena, uint32_t target) {
    constexpr uint32_t STW_R0_LR = 0x900B0004u; // stw r0, 4(r11)
    constexpr uint32_t LWZ_R0_LR = 0x800B0004u; // lwz r0, 4(r11)
    constexpr uint32_t MFLR_R31 = 0x7FE802A6u;  // mflr r31
    constexpr uint32_t MTLR_R0 = 0x7C0803A6u;   // mtlr r0
    constexpr uint32_t MR_R1_R11 = 0x7D615B78u; // mr r1, r11
    constexpr uint32_t BLR = 0x4E800020u;
    auto slot = [](uint32_t op, uint32_t reg) {
        return (op << 26) | (reg << 21) | (11u << 16) | ((0u - 4u * (32u - reg)) & 0xFFFFu);
    };

    // Call targets can be imports or garbage, which must not fault before the call is recorded.
    auto read = [&](uint32_t pc) {
        return arena.is_mapped(pc) && arena.is_mapped(pc + 3u) ? arena.r32(pc) : 0u;
    };
    const uint32_t first = read(target);
    const uint32_t op = first >> 26;
    const uint32_t first_reg = (first >> 21) & 31u;
    const bool is_save = op == 36u;
    if ((!is_save && op != 32u) || first_reg < 14u || first != slot(op, first_reg))
        return 0;

    uint32_t pc = target;
    auto match = [&](uint32_t word) {
        if (read(pc) != word)
            return false;
        pc += 4u;
        return true;
    };
    for (uint32_t reg = first_reg; reg < 31u; ++reg) {
        if (!match(slot(op, reg)))
            return 0;
    }
    // The variants for leaf functions leave the link register alone.
    if (is_save) {
        if (!match(slot(op, 31u)))
            return 0;
        if (match(STW_R0_LR) && !match(MFLR_R31))
            return 0;
    } else {
        const bool restores_lr = match(LWZ_R0_LR);
        if (!match(slot(op, 31u)))
            return 0;
        if (restores_lr && !(match(MTLR_R0) && match(MR_R1_R11)))
            return 0;
    }
    return match(BLR) ? pc - target : 0;
}

inline void record_call(const GuestArena& arena, VMResult& res, uint32_t target, bool is_tail,
                        const PPCState& st) {
    CallEvent ev;
    ev.target = target;
    ev.is_tail = is_tail;
    ev.allocation_size_index = allocation_size_index(st.pc);
    for (int i = 0; i < 8; ++i) {
        ev.gpr[i] = st.r[3 + i];
        ev.fpr[i] = st.f[1 + i];
        if (ev.allocation_size_index && i == ev.allocation_size_index)
            ev.allocation_size = read_stack_size(arena, ev.gpr[i]);
        else
            capture_arg_string(arena, ev.gpr[i], ev.str_arg[i]);
    }
    constexpr uint32_t kStackEnd = GuestArena::STACK_BASE + GuestArena::STACK_SIZE;
    for (uint32_t k = 0; k < CallEvent::MAX_STACK_ARGS; ++k) {
        uint32_t addr = st.r[1] + 8u + 4u * k;
        if (addr >= GuestArena::STACK_BASE && addr + 4u <= kStackEnd && arena.is_mapped(addr) &&
            arena.is_mapped(addr + 3u)) {
            ev.stack_args[k] = arena.r32(addr);
            capture_arg_string(arena, ev.stack_args[k], ev.stack_str_arg[k]);
            ev.num_stack_captured = static_cast<uint8_t>(k + 1u);
        } else {
            break;
        }
    }
    res.calls.push_back(std::move(ev));
}

} // namespace

uint32_t PPCVM::count_reachable_insns(const GuestArena& arena, uint32_t entry, uint32_t span_end) {
    if (span_end <= entry || ((span_end - entry) & 3u) != 0)
        return 0;
    const uint32_t n = (span_end - entry) / 4u;
    std::vector<uint32_t> words(n);
    bool has_bctr = false;
    for (uint32_t i = 0; i < n; ++i) {
        uint32_t pc = entry + i * 4u;
        if (!arena.is_mapped(pc))
            return i;
        uint32_t w = arena.r32(pc);
        words[i] = w;
        if ((w >> 26) == 19u && ((w >> 1) & 1023u) == 528u && (w & 1u) == 0u)
            has_bctr = true;
    }
    if (has_bctr) {
        // Functions with indirect jump-table bctr may target arbitrary blocks inside the span;
        // trim only trailing zero/nop alignment words so coverage stays conservatively <= 100%.
        uint32_t trimmed = n;
        while (trimmed > 1u && (words[trimmed - 1u] == 0u || words[trimmed - 1u] == 0x60000000u))
            --trimmed;
        return trimmed;
    }

    // Forward must-analysis tracking provably non-null pointers (stack r1 + offset, member
    // subobject r31/ptr + positive offset, and non-zero registers guarded by prior null checks)
    // to prune unreachable GHS placement-new / member-subobject null-check branches.
    struct ReachFact {
        uint32_t ptr_gpr = 0;
        uint32_t nz_gpr = 0;
        uint8_t cr_ne_mask = 0;
        uint8_t cr_cmp0_mask = 0;
        uint8_t cr_cmp0_reg[8] = {};
        bool r3_is_entry = false;
        bool r31_is_this = false;

        bool operator==(const ReachFact& o) const {
            if (ptr_gpr != o.ptr_gpr || nz_gpr != o.nz_gpr || cr_ne_mask != o.cr_ne_mask ||
                cr_cmp0_mask != o.cr_cmp0_mask || r3_is_entry != o.r3_is_entry ||
                r31_is_this != o.r31_is_this)
                return false;
            for (int f = 0; f < 8; ++f) {
                if ((cr_cmp0_mask & (1u << f)) && cr_cmp0_reg[f] != o.cr_cmp0_reg[f])
                    return false;
            }
            return true;
        }
        bool operator!=(const ReachFact& o) const { return !(*this == o); }
    };

    auto intersect_facts = [](const ReachFact& a, const ReachFact& b) -> ReachFact {
        ReachFact out;
        out.ptr_gpr = a.ptr_gpr & b.ptr_gpr;
        out.nz_gpr = a.nz_gpr & b.nz_gpr;
        out.cr_ne_mask = static_cast<uint8_t>(a.cr_ne_mask & b.cr_ne_mask);
        out.r3_is_entry = a.r3_is_entry && b.r3_is_entry;
        out.r31_is_this = a.r31_is_this && b.r31_is_this;
        uint8_t shared_cmp0 = static_cast<uint8_t>(a.cr_cmp0_mask & b.cr_cmp0_mask);
        for (int f = 0; f < 8; ++f) {
            if ((shared_cmp0 & (1u << f)) && a.cr_cmp0_reg[f] == b.cr_cmp0_reg[f]) {
                out.cr_cmp0_mask |= static_cast<uint8_t>(1u << f);
                out.cr_cmp0_reg[f] = a.cr_cmp0_reg[f];
            }
        }
        return out;
    };

    auto clear_cr = [](ReachFact& st, uint32_t crf) {
        uint8_t bit = static_cast<uint8_t>(1u << (crf & 7u));
        st.cr_ne_mask &= static_cast<uint8_t>(~bit);
        st.cr_cmp0_mask &= static_cast<uint8_t>(~bit);
    };

    auto clear_gpr = [](ReachFact& st, uint32_t reg) {
        reg &= 31u;
        st.ptr_gpr &= ~(1u << reg);
        st.nz_gpr &= ~(1u << reg);
        if (reg == 3u)
            st.r3_is_entry = false;
        if (reg == 31u)
            st.r31_is_this = false;
        for (int f = 0; f < 8; ++f) {
            if ((st.cr_cmp0_mask & (1u << f)) && st.cr_cmp0_reg[f] == reg)
                st.cr_cmp0_mask &= static_cast<uint8_t>(~(1u << f));
        }
    };

    auto apply_call_clobbers = [](ReachFact& st) {
        constexpr uint32_t kVolatileGpr = (1u << 0) | (0x3FFu << 3); // r0, r3..r12
        st.ptr_gpr &= ~kVolatileGpr;
        st.nz_gpr &= ~kVolatileGpr;
        st.r3_is_entry = false;
        constexpr uint8_t kCalleeSavedCr = 0x1Cu; // cr2..cr4
        st.cr_ne_mask &= kCalleeSavedCr;
        st.cr_cmp0_mask &= kCalleeSavedCr;
        for (int f = 0; f < 8; ++f) {
            if ((st.cr_cmp0_mask & (1u << f)) && (kVolatileGpr & (1u << st.cr_cmp0_reg[f])))
                st.cr_cmp0_mask &= static_cast<uint8_t>(~(1u << f));
        }
    };

    std::vector<uint8_t> visited(n, 0);
    std::vector<ReachFact> in_state(n);
    std::vector<uint32_t> worklist;
    worklist.reserve(n);

    auto push_edge = [&](uint32_t next_idx, const ReachFact& edge_state) {
        if (next_idx >= n)
            return;
        if (!visited[next_idx]) {
            visited[next_idx] = 1;
            in_state[next_idx] = edge_state;
            worklist.push_back(next_idx);
        } else {
            ReachFact joined = intersect_facts(in_state[next_idx], edge_state);
            if (joined != in_state[next_idx]) {
                in_state[next_idx] = joined;
                worklist.push_back(next_idx);
            }
        }
    };

    ReachFact init_fact;
    init_fact.ptr_gpr = (1u << 1);
    init_fact.nz_gpr = (1u << 1);
    init_fact.r3_is_entry = true;
    init_fact.r31_is_this = true;
    push_edge(0u, init_fact);

    while (!worklist.empty()) {
        uint32_t idx = worklist.back();
        worklist.pop_back();
        ReachFact st = in_state[idx];
        uint32_t w = words[idx];
        uint32_t op = w >> 26;
        bool lk = (w & 1u) != 0u;
        uint32_t bo = (w >> 21) & 31u;

        if (op == 18u) { // b / bl
            int32_t li = sext26(w & 0x03FFFFFCu);
            bool aa = (w & 2u) != 0u;
            uint32_t target =
                aa ? static_cast<uint32_t>(li) : (entry + idx * 4u + static_cast<uint32_t>(li));
            if (lk) {
                apply_call_clobbers(st);
                push_edge(idx + 1u, st);
            } else if (target >= entry && target < span_end && ((target - entry) & 3u) == 0u) {
                push_edge((target - entry) / 4u, st);
            }
            continue;
        }
        if (op == 16u) { // bc / bcl
            int32_t bd = sext16(w & 0xFFFCu);
            bool aa = (w & 2u) != 0u;
            uint32_t target =
                aa ? static_cast<uint32_t>(bd) : (entry + idx * 4u + static_cast<uint32_t>(bd));
            bool target_in_span =
                target >= entry && target < span_end && ((target - entry) & 3u) == 0u;
            uint32_t target_idx = target_in_span ? ((target - entry) / 4u) : n;
            bool uncond = (bo & 0x14u) == 0x14u;
            uint32_t bi = (w >> 16) & 31u;
            uint32_t crf = bi >> 2;
            bool is_eq_branch = !lk && ((bo & 0x14u) == 0x04u) && ((bi & 3u) == 2u);
            bool branch_on_eq = (bo & 0x08u) != 0u;

            if (is_eq_branch && (st.cr_ne_mask & (1u << crf))) {
                if (branch_on_eq) {
                    // beq on provably non-zero CR: never taken.
                    push_edge(idx + 1u, st);
                } else {
                    // bne on provably non-zero CR: always taken.
                    if (target_in_span)
                        push_edge(target_idx, st);
                }
                continue;
            }

            ReachFact fall_st = st;
            ReachFact taken_st = st;
            if (is_eq_branch && (st.cr_cmp0_mask & (1u << crf))) {
                uint32_t reg = st.cr_cmp0_reg[crf];
                if (branch_on_eq) {
                    fall_st.nz_gpr |= (1u << reg);
                    clear_gpr(taken_st, reg);
                } else {
                    taken_st.nz_gpr |= (1u << reg);
                    clear_gpr(fall_st, reg);
                }
            }
            if (lk)
                apply_call_clobbers(fall_st);
            if (lk || !uncond)
                push_edge(idx + 1u, fall_st);
            if (target_in_span)
                push_edge(target_idx, taken_st);
            continue;
        }
        if (op == 19u && ((w >> 1) & 1023u) == 16u) { // bclr / blr
            bool uncond = (bo & 0x14u) == 0x14u;
            if (lk)
                apply_call_clobbers(st);
            if (lk || !uncond)
                push_edge(idx + 1u, st);
            continue;
        }
        if (op == 31u && ((w >> 1) & 1023u) == 4u && bo == 31u) { // unconditional trap
            continue;
        }

        // Update abstract state for fallthrough instructions.
        uint32_t rd = (w >> 21) & 31u;
        uint32_t ra = (w >> 16) & 31u;
        uint32_t rb = (w >> 11) & 31u;
        if (op == 12u || op == 13u || op == 14u) { // addic, addic., addi
            int32_t simm = sext16(w);
            bool non_null_ptr = false;
            if (ra == 1u) {
                non_null_ptr = true;
            } else if (ra != 0u && simm > 0) {
                if ((st.ptr_gpr & (1u << ra)) != 0u || (ra == 31u && st.r31_is_this && rd != 31u) ||
                    ((st.nz_gpr & (1u << ra)) != 0u && rd != ra && simm >= 4)) {
                    non_null_ptr = true;
                }
            }
            clear_gpr(st, rd);
            if (non_null_ptr) {
                st.ptr_gpr |= (1u << rd);
                st.nz_gpr |= (1u << rd);
            }
            if (op == 13u) { // addic.
                clear_cr(st, 0u);
                if (non_null_ptr) {
                    st.cr_ne_mask |= 1u;
                } else {
                    st.cr_cmp0_mask |= 1u;
                    st.cr_cmp0_reg[0] = static_cast<uint8_t>(rd);
                }
            }
        } else if (op == 11u) { // cmpwi
            uint32_t crf = (w >> 23) & 7u;
            int32_t simm = sext16(w);
            clear_cr(st, crf);
            if (simm == 0) {
                if (((st.nz_gpr | st.ptr_gpr) & (1u << ra)) != 0u) {
                    st.cr_ne_mask |= static_cast<uint8_t>(1u << crf);
                } else {
                    st.cr_cmp0_mask |= static_cast<uint8_t>(1u << crf);
                    st.cr_cmp0_reg[crf] = static_cast<uint8_t>(ra);
                }
            } else if (simm < 0 && (st.ptr_gpr & (1u << ra)) != 0u) {
                st.cr_ne_mask |= static_cast<uint8_t>(1u << crf);
            }
        } else if (op == 10u) { // cmplwi
            uint32_t crf = (w >> 23) & 7u;
            uint32_t uimm = w & 0xFFFFu;
            clear_cr(st, crf);
            if (uimm == 0u) {
                if (((st.nz_gpr | st.ptr_gpr) & (1u << ra)) != 0u) {
                    st.cr_ne_mask |= static_cast<uint8_t>(1u << crf);
                } else {
                    st.cr_cmp0_mask |= static_cast<uint8_t>(1u << crf);
                    st.cr_cmp0_reg[crf] = static_cast<uint8_t>(ra);
                }
            }
        } else if (op == 31u) {
            uint32_t xo = (w >> 1) & 1023u;
            bool rc = (w & 1u) != 0u;
            if (xo == 444u && rd == rb) { // mr / mr. (or rA, rS, rS)
                bool src_ptr = (st.ptr_gpr & (1u << rd)) != 0u;
                bool src_nz = (st.nz_gpr & (1u << rd)) != 0u;
                bool src_entry_r3 = (rd == 3u && st.r3_is_entry);
                clear_gpr(st, ra);
                if (src_ptr)
                    st.ptr_gpr |= (1u << ra);
                if (src_nz)
                    st.nz_gpr |= (1u << ra);
                if (ra == 31u && src_entry_r3)
                    st.r31_is_this = true;
                if (rc) {
                    clear_cr(st, 0u);
                    if (src_ptr || src_nz) {
                        st.cr_ne_mask |= 1u;
                    } else {
                        st.cr_cmp0_mask |= 1u;
                        st.cr_cmp0_reg[0] = static_cast<uint8_t>(ra);
                    }
                }
            } else if (xo == 0u || xo == 32u || xo == 512u) { // cmp, cmpl, mcrxr
                clear_cr(st, (w >> 23) & 7u);
            } else if (xo == 144u) { // mtcrf
                st.cr_ne_mask = 0;
                st.cr_cmp0_mask = 0;
            } else if (xo == 151u || xo == 215u || xo == 407u || xo == 662u || xo == 918u ||
                       xo == 661u || xo == 725u || xo == 663u || xo == 727u || xo == 983u ||
                       xo == 467u || xo == 146u || xo == 86u || xo == 54u || xo == 278u ||
                       xo == 246u || xo == 1014u || xo == 982u || xo == 598u || xo == 854u) {
                // Stores without update, cache/sync/mtspr: no GPR written.
                if (rc)
                    clear_cr(st, 0u);
            } else if (xo == 150u) { // stwcx.
                clear_cr(st, 0u);
            } else if (xo == 183u || xo == 247u || xo == 439u || xo == 695u || xo == 759u) {
                // Store with update: writes rA (preserve r1 as stack pointer).
                if (ra != 1u)
                    clear_gpr(st, ra);
            } else if (xo == 28u || xo == 60u || xo == 124u || xo == 284u || xo == 316u ||
                       xo == 412u || xo == 444u || xo == 476u || xo == 24u || xo == 536u ||
                       xo == 792u || xo == 824u || xo == 922u || xo == 954u || xo == 26u) {
                // Logical / shift / extend / cntlzw: writes rA.
                clear_gpr(st, ra);
                if (rc)
                    clear_cr(st, 0u);
            } else {
                clear_gpr(st, rd);
                if (xo == 55u || xo == 119u || xo == 311u || xo == 375u)
                    clear_gpr(st, ra);
                if (rc)
                    clear_cr(st, 0u);
            }
        } else if (op == 19u) {
            uint32_t xo = (w >> 1) & 1023u;
            if (xo == 0u) { // mcrf
                clear_cr(st, (w >> 23) & 7u);
            } else if (xo == 33u || xo == 129u || xo == 193u || xo == 225u || xo == 257u ||
                       xo == 289u || xo == 417u || xo == 449u) {
                clear_cr(st, rd >> 2);
            } else if (xo == 528u && lk) { // bctrl
                apply_call_clobbers(st);
            }
        } else if (op == 7u || op == 8u || op == 15u) { // mulli, subfic, addis
            clear_gpr(st, rd);
        } else if (op == 20u || op == 21u || op == 23u) { // rlwimi, rlwinm, rlwnm
            clear_gpr(st, ra);
            if (w & 1u)
                clear_cr(st, 0u);
        } else if (op == 24u || op == 25u || op == 26u || op == 27u) { // ori, oris, xori, xoris
            clear_gpr(st, ra);
        } else if (op == 28u || op == 29u) { // andi., andis.
            clear_gpr(st, ra);
            clear_cr(st, 0u);
        } else if (op == 32u || op == 34u || op == 40u || op == 42u) { // lwz, lbz, lhz, lha
            clear_gpr(st, rd);
        } else if (op == 33u || op == 35u || op == 41u || op == 43u) { // lwzu, lbzu, lhzu, lhau
            clear_gpr(st, rd);
            clear_gpr(st, ra);
        } else if (op == 46u) { // lmw
            for (uint32_t r = rd; r < 32u; ++r)
                clear_gpr(st, r);
        } else if (op == 37u) { // stwu
            if (ra != 1u)
                clear_gpr(st, ra);
        } else if (op == 39u || op == 45u || op == 49u || op == 51u || op == 53u || op == 55u ||
                   op == 57u || op == 61u) { // other update-form loads/stores
            if (ra != 1u)
                clear_gpr(st, ra);
        } else if (op == 63u) {
            uint32_t xo = (w >> 1) & 1023u;
            if (xo == 0u || xo == 32u || xo == 64u)
                clear_cr(st, (w >> 23) & 7u);
            else if (w & 1u)
                clear_cr(st, 1u);
        } else if (op == 59u || op == 4u) {
            if (w & 1u)
                clear_cr(st, 1u);
        }

        push_edge(idx + 1u, st);
    }

    uint32_t count = 0;
    for (uint8_t v : visited)
        count += v;
    return count;
}

VMResult PPCVM::run(GuestArena& arena, PPCState& st, uint32_t entry, uint32_t span_end,
                    const CallInterceptor& on_call, CoverageTracker* cov, uint64_t max_steps,
                    const std::unordered_map<uint32_t, uint32_t>* follow_spans) {
    VMResult res;
    st.pc = entry;
    st.lr = RETURN_SENTINEL;

    struct Frame {
        uint32_t start;
        uint32_t end;
        uint32_t return_pc;
    };
    std::vector<Frame> frames;
    frames.push_back({entry, span_end, RETURN_SENTINEL});

    uint32_t fault_addr = 0;
    bool no_fault = arena.run_guarded(
        [&]() {
            while (st.pc != RETURN_SENTINEL) {
                if (res.steps >= max_steps) {
                    res.timed_out = true;
                    res.error = "max step limit exceeded";
                    return;
                }
                ++res.steps;
                uint32_t pc = st.pc;
                uint32_t cur_start = frames.back().start;
                uint32_t cur_end = frames.back().end;
                bool top_frame = (frames.size() == 1 && pc >= entry && pc < span_end);
                if (cov && top_frame)
                    cov->executed_pcs.insert(pc);
                uint32_t w = arena.r32(pc);
                uint32_t next_pc = pc + 4u;

                auto try_follow = [&](uint32_t target, bool is_tail, uint32_t ret_pc) -> bool {
                    // Never follow recursive calls back into the top-level function under test.
                    if (target == entry)
                        return false;
                    uint32_t size = 0;
                    if (follow_spans && frames.size() < 16) {
                        auto it = follow_spans->find(target);
                        if (it != follow_spans->end())
                            size = it->second;
                    }
                    if (size == 0)
                        size = register_helper_size(arena, target);
                    if (size == 0)
                        return false;
                    if (is_tail) {
                        frames.back().start = target;
                        frames.back().end = target + size;
                    } else {
                        st.lr = ret_pc;
                        frames.push_back({target, target + size, ret_pc});
                    }
                    next_pc = target;
                    return true;
                };

                uint32_t op = w >> 26;
                uint32_t rd = (w >> 21) & 31u;
                uint32_t ra = (w >> 16) & 31u;
                uint32_t rb = (w >> 11) & 31u;
                uint32_t rc_bit = w & 1u;

                auto ea_d = [&](uint32_t base_reg, int32_t d) -> uint32_t {
                    return (base_reg == 0 ? 0u : st.r[base_reg]) + static_cast<uint32_t>(d);
                };
                auto ea_x = [&](uint32_t base_reg, uint32_t idx_reg) -> uint32_t {
                    return (base_reg == 0 ? 0u : st.r[base_reg]) + st.r[idx_reg];
                };

                switch (op) {
                case 4: { // Paired Singles (Espresso)
                    uint32_t xo5 = (w >> 1) & 31u;
                    uint32_t xo10 = (w >> 1) & 1023u;
                    uint32_t rc_f = (w >> 6) & 31u;
                    auto set_ps = [&](uint32_t dst, float a, float b) {
                        st.f[dst] = static_cast<double>(a);
                        st.ps1[dst] = static_cast<double>(b);
                    };
                    if (xo5 == 10) { // ps_sum0
                        set_ps(rd, float(st.f[ra] + st.ps1[rb]), float(st.ps1[rc_f]));
                    } else if (xo5 == 11) { // ps_sum1
                        set_ps(rd, float(st.f[rc_f]), float(st.f[ra] + st.ps1[rb]));
                    } else if (xo5 == 12) { // ps_muls0
                        set_ps(rd, float(st.f[ra] * st.f[rc_f]), float(st.ps1[ra] * st.f[rc_f]));
                    } else if (xo5 == 13) { // ps_muls1
                        set_ps(rd, float(st.f[ra] * st.ps1[rc_f]),
                               float(st.ps1[ra] * st.ps1[rc_f]));
                    } else if (xo5 == 14) { // ps_madds0
                        set_ps(rd, float(std::fma(st.f[ra], st.f[rc_f], st.f[rb])),
                               float(std::fma(st.ps1[ra], st.f[rc_f], st.ps1[rb])));
                    } else if (xo5 == 15) { // ps_madds1
                        set_ps(rd, float(std::fma(st.f[ra], st.ps1[rc_f], st.f[rb])),
                               float(std::fma(st.ps1[ra], st.ps1[rc_f], st.ps1[rb])));
                    } else if (xo5 == 18) { // ps_div
                        set_ps(rd, float(st.f[ra] / st.f[rb]), float(st.ps1[ra] / st.ps1[rb]));
                    } else if (xo5 == 20) { // ps_sub
                        set_ps(rd, float(st.f[ra] - st.f[rb]), float(st.ps1[ra] - st.ps1[rb]));
                    } else if (xo5 == 21) { // ps_add
                        set_ps(rd, float(st.f[ra] + st.f[rb]), float(st.ps1[ra] + st.ps1[rb]));
                    } else if (xo5 == 23) { // ps_sel
                        st.f[rd] = (st.f[ra] >= 0.0) ? st.f[rc_f] : st.f[rb];
                        st.ps1[rd] = (st.ps1[ra] >= 0.0) ? st.ps1[rc_f] : st.ps1[rb];
                    } else if (xo5 == 24) { // ps_res
                        set_ps(rd, float(1.0 / st.f[rb]), float(1.0 / st.ps1[rb]));
                    } else if (xo5 == 25) { // ps_mul
                        set_ps(rd, float(st.f[ra] * st.f[rc_f]), float(st.ps1[ra] * st.ps1[rc_f]));
                    } else if (xo5 == 26) { // ps_rsqrte
                        set_ps(rd, float(1.0 / std::sqrt(st.f[rb])),
                               float(1.0 / std::sqrt(st.ps1[rb])));
                    } else if (xo5 == 28) { // ps_msub
                        set_ps(rd, float(std::fma(st.f[ra], st.f[rc_f], -st.f[rb])),
                               float(std::fma(st.ps1[ra], st.ps1[rc_f], -st.ps1[rb])));
                    } else if (xo5 == 29) { // ps_madd
                        set_ps(rd, float(std::fma(st.f[ra], st.f[rc_f], st.f[rb])),
                               float(std::fma(st.ps1[ra], st.ps1[rc_f], st.ps1[rb])));
                    } else if (xo5 == 30) { // ps_nmsub
                        set_ps(rd, float(-std::fma(st.f[ra], st.f[rc_f], -st.f[rb])),
                               float(-std::fma(st.ps1[ra], st.ps1[rc_f], -st.ps1[rb])));
                    } else if (xo5 == 31) { // ps_nmadd
                        set_ps(rd, float(-std::fma(st.f[ra], st.f[rc_f], st.f[rb])),
                               float(-std::fma(st.ps1[ra], st.ps1[rc_f], st.ps1[rb])));
                    } else if (xo10 == 0 || xo10 == 32) { // ps_cmpu0 / ps_cmpo0
                        set_cr_f(st, rd >> 2, st.f[ra], st.f[rb]);
                    } else if (xo10 == 64 || xo10 == 96) { // ps_cmpu1 / ps_cmpo1
                        set_cr_f(st, rd >> 2, st.ps1[ra], st.ps1[rb]);
                    } else if (xo10 == 40) { // ps_neg
                        st.f[rd] = -st.f[rb];
                        st.ps1[rd] = -st.ps1[rb];
                    } else if (xo10 == 72) { // ps_mr
                        st.f[rd] = st.f[rb];
                        st.ps1[rd] = st.ps1[rb];
                    } else if (xo10 == 136) { // ps_nabs
                        st.f[rd] = -std::fabs(st.f[rb]);
                        st.ps1[rd] = -std::fabs(st.ps1[rb]);
                    } else if (xo10 == 264) { // ps_abs
                        st.f[rd] = std::fabs(st.f[rb]);
                        st.ps1[rd] = std::fabs(st.ps1[rb]);
                    } else if (xo10 == 528) { // ps_merge00
                        double a0 = st.f[ra], b0 = st.f[rb];
                        st.f[rd] = a0;
                        st.ps1[rd] = b0;
                    } else if (xo10 == 560) { // ps_merge01
                        double a0 = st.f[ra], b1 = st.ps1[rb];
                        st.f[rd] = a0;
                        st.ps1[rd] = b1;
                    } else if (xo10 == 592) { // ps_merge10
                        double a1 = st.ps1[ra], b0 = st.f[rb];
                        st.f[rd] = a1;
                        st.ps1[rd] = b0;
                    } else if (xo10 == 624) { // ps_merge11
                        double a1 = st.ps1[ra], b1 = st.ps1[rb];
                        st.f[rd] = a1;
                        st.ps1[rd] = b1;
                    } else if (((w >> 1) & 63u) == 6 || ((w >> 1) & 63u) == 38) { // psq_lx/lux
                        bool upd = ((w >> 1) & 63u) == 38;
                        uint32_t W = (w >> 10) & 1u;
                        uint32_t I = (w >> 7) & 7u;
                        uint32_t gqr = st.gqr[I];
                        uint32_t ld_type = (gqr >> 16) & 7u;
                        uint32_t ld_scale = (gqr >> 24) & 63u;
                        uint32_t addr = ea_x(ra, rb);
                        uint32_t stride = 4;
                        st.f[rd] = ps_dequantize(arena, addr, ld_type, ld_scale, stride);
                        st.ps1[rd] =
                            W ? 1.0
                              : ps_dequantize(arena, addr + stride, ld_type, ld_scale, stride);
                        if (upd)
                            st.r[ra] = addr;
                    } else if (((w >> 1) & 63u) == 7 || ((w >> 1) & 63u) == 39) { // psq_stx/stux
                        bool upd = ((w >> 1) & 63u) == 39;
                        uint32_t W = (w >> 10) & 1u;
                        uint32_t I = (w >> 7) & 7u;
                        uint32_t gqr = st.gqr[I];
                        uint32_t st_type = gqr & 7u;
                        uint32_t st_scale = (gqr >> 8) & 63u;
                        uint32_t addr = ea_x(ra, rb);
                        uint32_t stride = 4;
                        ps_quantize(arena, addr, st.f[rd], st_type, st_scale, stride);
                        if (!W)
                            ps_quantize(arena, addr + stride, st.ps1[rd], st_type, st_scale,
                                        stride);
                        if (upd)
                            st.r[ra] = addr;
                    } else {
                        res.unsupported_insn = true;
                        res.bad_pc = pc;
                        res.bad_word = w;
                        res.error = "unsupported opcode 4";
                        return;
                    }
                    break;
                }
                case 7: // mulli
                    st.r[rd] = static_cast<uint32_t>(static_cast<int32_t>(st.r[ra]) * sext16(w));
                    break;
                case 8: { // subfic
                    uint32_t imm = static_cast<uint32_t>(sext16(w));
                    uint64_t r = uint64_t(~st.r[ra]) + imm + 1u;
                    st.r[rd] = static_cast<uint32_t>(r);
                    set_xer_ca(st, (r >> 32) != 0);
                    break;
                }
                case 10: // cmpli
                    set_cr_u(st, rd >> 2, st.r[ra], w & 0xFFFFu);
                    break;
                case 11: // cmpi
                    set_cr_s(st, rd >> 2, static_cast<int32_t>(st.r[ra]), sext16(w));
                    break;
                case 12:   // addic
                case 13: { // addic.
                    uint64_t r = uint64_t(st.r[ra]) + static_cast<uint32_t>(sext16(w));
                    st.r[rd] = static_cast<uint32_t>(r);
                    set_xer_ca(st, (r >> 32) != 0);
                    if (op == 13)
                        update_cr0(st, st.r[rd]);
                    break;
                }
                case 14: // addi
                    st.r[rd] = (ra == 0 ? 0u : st.r[ra]) + static_cast<uint32_t>(sext16(w));
                    break;
                case 15: // addis
                    st.r[rd] = (ra == 0 ? 0u : st.r[ra]) + ((w & 0xFFFFu) << 16);
                    break;
                case 16: { // bc
                    bool aa = (w & 2u) != 0;
                    bool lk = (w & 1u) != 0;
                    int32_t bd = sext16(w & 0xFFFCu);
                    uint32_t target =
                        aa ? static_cast<uint32_t>(bd) : (pc + static_cast<uint32_t>(bd));
                    if (cond_ok(st, rd, ra)) {
                        if (lk) {
                            st.lr = next_pc;
                            if (target == next_pc) {
                                // bcl $+4 PIC trick
                            } else if (target < cur_start || target >= cur_end) {
                                if (!try_follow(target, false, next_pc)) {
                                    record_call(arena, res, target, false, st);
                                    if (on_call)
                                        on_call(target, false, st);
                                }
                                break;
                            }
                        } else if (target < cur_start || target >= cur_end) {
                            if (!try_follow(target, true, frames.back().return_pc)) {
                                record_call(arena, res, target, true, st);
                                if (on_call)
                                    on_call(target, true, st);
                                uint32_t ret = frames.back().return_pc;
                                if (frames.size() > 1)
                                    frames.pop_back();
                                st.pc = ret;
                                continue;
                            }
                            break;
                        }
                        if (cov && top_frame)
                            cov->edges.insert((uint64_t(pc) << 32) | target);
                        next_pc = target;
                    } else {
                        if (cov && top_frame)
                            cov->edges.insert((uint64_t(pc) << 32) | next_pc);
                    }
                    break;
                }
                case 18: { // b / bl
                    bool aa = (w & 2u) != 0;
                    bool lk = (w & 1u) != 0;
                    int32_t li = sext26(w & 0x03FFFFFCu);
                    uint32_t target =
                        aa ? static_cast<uint32_t>(li) : (pc + static_cast<uint32_t>(li));
                    if (lk) {
                        st.lr = next_pc;
                        if (target == next_pc) {
                            // bl $+4
                        } else if (!try_follow(target, false, next_pc)) {
                            record_call(arena, res, target, false, st);
                            if (on_call)
                                on_call(target, false, st);
                        }
                    } else {
                        if (target < cur_start || target >= cur_end) {
                            if (!try_follow(target, true, frames.back().return_pc)) {
                                record_call(arena, res, target, true, st);
                                if (on_call)
                                    on_call(target, true, st);
                                uint32_t ret = frames.back().return_pc;
                                if (frames.size() > 1)
                                    frames.pop_back();
                                st.pc = ret;
                                continue;
                            }
                            break;
                        }
                        if (cov && top_frame)
                            cov->edges.insert((uint64_t(pc) << 32) | target);
                        next_pc = target;
                    }
                    break;
                }
                case 19: { // CR ops, bclr, bcctr, isync
                    uint32_t xo = (w >> 1) & 1023u;
                    if (xo == 16) { // bclr / bclrl
                        bool lk = (w & 1u) != 0;
                        if (cond_ok(st, rd, ra)) {
                            uint32_t target = st.lr & ~3u;
                            if (lk)
                                st.lr = next_pc;
                            if (frames.size() > 1 && target == frames.back().return_pc) {
                                frames.pop_back();
                            }
                            if (cov && top_frame)
                                cov->edges.insert((uint64_t(pc) << 32) | target);
                            next_pc = target;
                        } else {
                            if (cov && top_frame)
                                cov->edges.insert((uint64_t(pc) << 32) | next_pc);
                        }
                    } else if (xo == 528) { // bcctr / bcctrl
                        bool lk = (w & 1u) != 0;
                        if (cond_ok(st, rd, ra)) {
                            uint32_t target = st.ctr & ~3u;
                            if (lk) {
                                st.lr = next_pc;
                                if (!try_follow(target, false, next_pc)) {
                                    record_call(arena, res, target, false, st);
                                    if (on_call)
                                        on_call(target, false, st);
                                }
                            } else if (target >= cur_start && target < cur_end) {
                                if (cov && top_frame)
                                    cov->edges.insert((uint64_t(pc) << 32) | target);
                                next_pc = target;
                            } else if (!try_follow(target, true, frames.back().return_pc)) {
                                record_call(arena, res, target, true, st);
                                if (on_call)
                                    on_call(target, true, st);
                                uint32_t ret = frames.back().return_pc;
                                if (frames.size() > 1)
                                    frames.pop_back();
                                st.pc = ret;
                                continue;
                            }
                        } else {
                            if (cov && top_frame)
                                cov->edges.insert((uint64_t(pc) << 32) | next_pc);
                        }
                    } else if (xo == 0) { // mcrf
                        uint32_t crfD = rd >> 2;
                        uint32_t crfS = ra >> 2;
                        uint32_t bits = (st.cr >> ((7u - crfS) * 4u)) & 0xFu;
                        set_cr_field(st, crfD, bits);
                    } else if (xo == 33) { // crnor
                        set_cr_bit(st, rd, ~(get_cr_bit(st, ra) | get_cr_bit(st, rb)));
                    } else if (xo == 129) { // crandc
                        set_cr_bit(st, rd, get_cr_bit(st, ra) & ~get_cr_bit(st, rb));
                    } else if (xo == 150) { // isync
                        // no-op in single-threaded VM
                    } else if (xo == 193) { // crxor
                        set_cr_bit(st, rd, get_cr_bit(st, ra) ^ get_cr_bit(st, rb));
                    } else if (xo == 225) { // crnand
                        set_cr_bit(st, rd, ~(get_cr_bit(st, ra) & get_cr_bit(st, rb)));
                    } else if (xo == 257) { // crand
                        set_cr_bit(st, rd, get_cr_bit(st, ra) & get_cr_bit(st, rb));
                    } else if (xo == 289) { // creqv
                        set_cr_bit(st, rd, ~(get_cr_bit(st, ra) ^ get_cr_bit(st, rb)));
                    } else if (xo == 417) { // crorc
                        set_cr_bit(st, rd, get_cr_bit(st, ra) | ~get_cr_bit(st, rb));
                    } else if (xo == 449) { // cror
                        set_cr_bit(st, rd, get_cr_bit(st, ra) | get_cr_bit(st, rb));
                    } else {
                        res.unsupported_insn = true;
                        res.bad_pc = pc;
                        res.bad_word = w;
                        res.error = "unsupported opcode 19";
                        return;
                    }
                    break;
                }
                case 20: { // rlwimi
                    uint32_t sh = rb;
                    uint32_t mb = (w >> 6) & 31u;
                    uint32_t me = (w >> 1) & 31u;
                    uint32_t m = ppc_mask(mb, me);
                    st.r[ra] = (rotl32(st.r[rd], sh) & m) | (st.r[ra] & ~m);
                    if (rc_bit)
                        update_cr0(st, st.r[ra]);
                    break;
                }
                case 21: { // rlwinm
                    uint32_t sh = rb;
                    uint32_t mb = (w >> 6) & 31u;
                    uint32_t me = (w >> 1) & 31u;
                    st.r[ra] = rotl32(st.r[rd], sh) & ppc_mask(mb, me);
                    if (rc_bit)
                        update_cr0(st, st.r[ra]);
                    break;
                }
                case 23: { // rlwnm
                    uint32_t sh = st.r[rb] & 31u;
                    uint32_t mb = (w >> 6) & 31u;
                    uint32_t me = (w >> 1) & 31u;
                    st.r[ra] = rotl32(st.r[rd], sh) & ppc_mask(mb, me);
                    if (rc_bit)
                        update_cr0(st, st.r[ra]);
                    break;
                }
                case 24: // ori
                    st.r[ra] = st.r[rd] | (w & 0xFFFFu);
                    break;
                case 25: // oris
                    st.r[ra] = st.r[rd] | ((w & 0xFFFFu) << 16);
                    break;
                case 26: // xori
                    st.r[ra] = st.r[rd] ^ (w & 0xFFFFu);
                    break;
                case 27: // xoris
                    st.r[ra] = st.r[rd] ^ ((w & 0xFFFFu) << 16);
                    break;
                case 28: // andi.
                    st.r[ra] = st.r[rd] & (w & 0xFFFFu);
                    update_cr0(st, st.r[ra]);
                    break;
                case 29: // andis.
                    st.r[ra] = st.r[rd] & ((w & 0xFFFFu) << 16);
                    update_cr0(st, st.r[ra]);
                    break;
                case 31: { // Extended ALU, indexed loads/stores, SPRs
                    uint32_t xo = (w >> 1) & 1023u;
                    uint32_t xo9 = (w >> 1) & 511u;
                    bool oe = ((w >> 10) & 1u) != 0;
                    switch (xo) {
                    case 0: // cmp
                        set_cr_s(st, rd >> 2, static_cast<int32_t>(st.r[ra]),
                                 static_cast<int32_t>(st.r[rb]));
                        break;
                    case 4: { // tw
                        int32_t sa = static_cast<int32_t>(st.r[ra]);
                        int32_t sb = static_cast<int32_t>(st.r[rb]);
                        uint32_t ua = st.r[ra];
                        uint32_t ub = st.r[rb];
                        bool trap = ((rd & 16u) && sa < sb) || ((rd & 8u) && sa > sb) ||
                                    ((rd & 4u) && sa == sb) || ((rd & 2u) && ua < ub) ||
                                    ((rd & 1u) && ua > ub);
                        if (trap) {
                            res.faulted = true;
                            res.fault_addr = pc;
                            res.error = "PPC tw trap";
                            return;
                        }
                        break;
                    }
                    case 32: // cmpl
                        set_cr_u(st, rd >> 2, st.r[ra], st.r[rb]);
                        break;
                    case 19: // mfcr
                        st.r[rd] = st.cr;
                        break;
                    case 144: { // mtcrf
                        uint32_t crm = (w >> 12) & 0xFFu;
                        uint32_t mask = 0;
                        for (int i = 0; i < 8; ++i)
                            if (crm & (1u << i))
                                mask |= 0xFu << (i * 4);
                        st.cr = (st.cr & ~mask) | (st.r[rd] & mask);
                        break;
                    }
                    case 20: { // lwarx
                        uint32_t a = ea_x(ra, rb);
                        uint32_t v = arena.r32(a);
                        st.r[rd] = v;
                        st.res_addr = a;
                        st.res_val = v;
                        st.has_res = true;
                        break;
                    }
                    case 150: { // stwcx.
                        uint32_t a = ea_x(ra, rb);
                        uint32_t bits = xer_so(st) ? 1u : 0u;
                        if (st.has_res && st.res_addr == a) {
                            arena.w32(a, st.r[rd]);
                            bits |= 2u; // EQ = stored
                        }
                        st.has_res = false;
                        set_cr_field(st, 0, bits);
                        break;
                    }
                    case 23: // lwzx
                        st.r[rd] = arena.r32(ea_x(ra, rb));
                        break;
                    case 55: { // lwzux
                        uint32_t a = st.r[ra] + st.r[rb];
                        st.r[rd] = arena.r32(a);
                        st.r[ra] = a;
                        break;
                    }
                    case 87: // lbzx
                        st.r[rd] = arena.r8(ea_x(ra, rb));
                        break;
                    case 119: { // lbzux
                        uint32_t a = st.r[ra] + st.r[rb];
                        st.r[rd] = arena.r8(a);
                        st.r[ra] = a;
                        break;
                    }
                    case 151: // stwx
                        arena.w32(ea_x(ra, rb), st.r[rd]);
                        break;
                    case 183: { // stwux
                        uint32_t a = st.r[ra] + st.r[rb];
                        arena.w32(a, st.r[rd]);
                        st.r[ra] = a;
                        break;
                    }
                    case 215: // stbx
                        arena.w8(ea_x(ra, rb), static_cast<uint8_t>(st.r[rd]));
                        break;
                    case 247: { // stbux
                        uint32_t a = st.r[ra] + st.r[rb];
                        arena.w8(a, static_cast<uint8_t>(st.r[rd]));
                        st.r[ra] = a;
                        break;
                    }
                    case 279: // lhzx
                        st.r[rd] = arena.r16(ea_x(ra, rb));
                        break;
                    case 311: { // lhzux
                        uint32_t a = st.r[ra] + st.r[rb];
                        st.r[rd] = arena.r16(a);
                        st.r[ra] = a;
                        break;
                    }
                    case 343: // lhax
                        st.r[rd] = static_cast<uint32_t>(
                            static_cast<int32_t>(static_cast<int16_t>(arena.r16(ea_x(ra, rb)))));
                        break;
                    case 375: { // lhaux
                        uint32_t a = st.r[ra] + st.r[rb];
                        st.r[rd] = static_cast<uint32_t>(
                            static_cast<int32_t>(static_cast<int16_t>(arena.r16(a))));
                        st.r[ra] = a;
                        break;
                    }
                    case 407: // sthx
                        arena.w16(ea_x(ra, rb), static_cast<uint16_t>(st.r[rd]));
                        break;
                    case 439: { // sthux
                        uint32_t a = st.r[ra] + st.r[rb];
                        arena.w16(a, static_cast<uint16_t>(st.r[rd]));
                        st.r[ra] = a;
                        break;
                    }
                    case 534: // lwbrx
                        st.r[rd] = __builtin_bswap32(arena.r32(ea_x(ra, rb)));
                        break;
                    case 662: // stwbrx
                        arena.w32(ea_x(ra, rb), __builtin_bswap32(st.r[rd]));
                        break;
                    case 790: // lhbrx
                        st.r[rd] = __builtin_bswap16(arena.r16(ea_x(ra, rb)));
                        break;
                    case 918: // sthbrx
                        arena.w16(ea_x(ra, rb), __builtin_bswap16(static_cast<uint16_t>(st.r[rd])));
                        break;
                    case 535: { // lfsx
                        const double value = f32_bits_to_f64(arena.r32(ea_x(ra, rb)));
                        st.f[rd] = value;
                        st.ps1[rd] = value;
                        break;
                    }
                    case 567: { // lfsux
                        uint32_t a = st.r[ra] + st.r[rb];
                        const double value = f32_bits_to_f64(arena.r32(a));
                        st.f[rd] = value;
                        st.ps1[rd] = value;
                        st.r[ra] = a;
                        break;
                    }
                    case 599: // lfdx
                        st.f[rd] = u64_to_f64(arena.r64(ea_x(ra, rb)));
                        break;
                    case 631: { // lfdux
                        uint32_t a = st.r[ra] + st.r[rb];
                        st.f[rd] = u64_to_f64(arena.r64(a));
                        st.r[ra] = a;
                        break;
                    }
                    case 663: // stfsx
                        arena.w32(ea_x(ra, rb), f64_to_f32_bits(st.f[rd]));
                        break;
                    case 695: { // stfsux
                        uint32_t a = st.r[ra] + st.r[rb];
                        arena.w32(a, f64_to_f32_bits(st.f[rd]));
                        st.r[ra] = a;
                        break;
                    }
                    case 727: // stfdx
                        arena.w64(ea_x(ra, rb), f64_to_u64(st.f[rd]));
                        break;
                    case 759: { // stfdux
                        uint32_t a = st.r[ra] + st.r[rb];
                        arena.w64(a, f64_to_u64(st.f[rd]));
                        st.r[ra] = a;
                        break;
                    }
                    case 983: // stfiwx
                        arena.w32(ea_x(ra, rb), static_cast<uint32_t>(f64_to_u64(st.f[rd])));
                        break;
                    case 24: { // slw
                        uint32_t n = st.r[rb] & 63u;
                        st.r[ra] = (n >= 32u) ? 0u : (st.r[rd] << n);
                        if (rc_bit)
                            update_cr0(st, st.r[ra]);
                        break;
                    }
                    case 26: // cntlzw
                        st.r[ra] = st.r[rd] ? static_cast<uint32_t>(__builtin_clz(st.r[rd])) : 32u;
                        if (rc_bit)
                            update_cr0(st, st.r[ra]);
                        break;
                    case 28: // and
                        st.r[ra] = st.r[rd] & st.r[rb];
                        if (rc_bit)
                            update_cr0(st, st.r[ra]);
                        break;
                    case 60: // andc
                        st.r[ra] = st.r[rd] & ~st.r[rb];
                        if (rc_bit)
                            update_cr0(st, st.r[ra]);
                        break;
                    case 124: // nor
                        st.r[ra] = ~(st.r[rd] | st.r[rb]);
                        if (rc_bit)
                            update_cr0(st, st.r[ra]);
                        break;
                    case 284: // eqv
                        st.r[ra] = ~(st.r[rd] ^ st.r[rb]);
                        if (rc_bit)
                            update_cr0(st, st.r[ra]);
                        break;
                    case 316: // xor
                        st.r[ra] = st.r[rd] ^ st.r[rb];
                        if (rc_bit)
                            update_cr0(st, st.r[ra]);
                        break;
                    case 412: // orc
                        st.r[ra] = st.r[rd] | ~st.r[rb];
                        if (rc_bit)
                            update_cr0(st, st.r[ra]);
                        break;
                    case 444: // or
                        st.r[ra] = st.r[rd] | st.r[rb];
                        if (rc_bit)
                            update_cr0(st, st.r[ra]);
                        break;
                    case 476: // nand
                        st.r[ra] = ~(st.r[rd] & st.r[rb]);
                        if (rc_bit)
                            update_cr0(st, st.r[ra]);
                        break;
                    case 536: { // srw
                        uint32_t n = st.r[rb] & 63u;
                        st.r[ra] = (n >= 32u) ? 0u : (st.r[rd] >> n);
                        if (rc_bit)
                            update_cr0(st, st.r[ra]);
                        break;
                    }
                    case 792: { // sraw
                        uint32_t n = st.r[rb] & 63u;
                        int32_t s = static_cast<int32_t>(st.r[rd]);
                        if (n == 0) {
                            st.r[ra] = st.r[rd];
                            set_xer_ca(st, false);
                        } else if (n >= 32u) {
                            st.r[ra] = (s < 0) ? 0xFFFFFFFFu : 0u;
                            set_xer_ca(st, s < 0);
                        } else {
                            st.r[ra] = static_cast<uint32_t>(s >> n);
                            set_xer_ca(st, s < 0 && (st.r[rd] & ((1u << n) - 1u)) != 0);
                        }
                        if (rc_bit)
                            update_cr0(st, st.r[ra]);
                        break;
                    }
                    case 824: { // srawi
                        uint32_t n = rb;
                        int32_t s = static_cast<int32_t>(st.r[rd]);
                        if (n == 0) {
                            st.r[ra] = st.r[rd];
                            set_xer_ca(st, false);
                        } else {
                            st.r[ra] = static_cast<uint32_t>(s >> n);
                            set_xer_ca(st, s < 0 && (st.r[rd] & ((1u << n) - 1u)) != 0);
                        }
                        if (rc_bit)
                            update_cr0(st, st.r[ra]);
                        break;
                    }
                    case 922: // extsh
                        st.r[ra] = static_cast<uint32_t>(
                            static_cast<int32_t>(static_cast<int16_t>(st.r[rd])));
                        if (rc_bit)
                            update_cr0(st, st.r[ra]);
                        break;
                    case 954: // extsb
                        st.r[ra] = static_cast<uint32_t>(
                            static_cast<int32_t>(static_cast<int8_t>(st.r[rd])));
                        if (rc_bit)
                            update_cr0(st, st.r[ra]);
                        break;
                    case 339: { // mfspr
                        uint32_t spr = ((rb & 31u) << 5) | (ra & 31u);
                        if (spr == 1)
                            st.r[rd] = st.xer;
                        else if (spr == 8)
                            st.r[rd] = st.lr;
                        else if (spr == 9)
                            st.r[rd] = st.ctr;
                        else if (spr >= 912 && spr <= 919)
                            st.r[rd] = st.gqr[spr - 912];
                        else
                            st.r[rd] = 0;
                        break;
                    }
                    case 467: { // mtspr
                        uint32_t spr = ((rb & 31u) << 5) | (ra & 31u);
                        if (spr == 1)
                            st.xer = st.r[rd];
                        else if (spr == 8)
                            st.lr = st.r[rd];
                        else if (spr == 9)
                            st.ctr = st.r[rd];
                        else if (spr >= 912 && spr <= 919)
                            st.gqr[spr - 912] = st.r[rd];
                        break;
                    }
                    case 54:  // dcbst
                    case 86:  // dcbf
                    case 246: // dcbtst
                    case 278: // dcbt
                    case 598: // sync
                    case 854: // eieio
                    case 982: // icbi
                        break;
                    case 371: { // mftb
                        uint32_t tbr = ((rb & 31u) << 5) | (ra & 31u);
                        if (tbr == 268u && on_call) {
                            // The time differs between runs, so both sides have to get it from the
                            // mocked call. Only the destination register is changed.
                            record_call(arena, res, READ_TIME_BASE_TARGET, false, st);
                            PPCState call_state = st;
                            on_call(READ_TIME_BASE_TARGET, false, call_state);
                            st.r[rd] = call_state.r[3];
                            break;
                        }
                        uint64_t tb = res.steps;
                        if (tbr == 268u)
                            st.r[rd] = static_cast<uint32_t>(tb);
                        else if (tbr == 269u)
                            st.r[rd] = static_cast<uint32_t>(tb >> 32);
                        else
                            st.r[rd] = 0u;
                        break;
                    }
                    case 597: { // lswi
                        uint32_t ea = (ra == 0u) ? 0u : st.r[ra];
                        uint32_t n = (rb == 0u) ? 32u : rb;
                        uint32_t r = rd;
                        uint32_t shift = 24u;
                        uint32_t acc = 0u;
                        for (uint32_t k = 0; k < n; ++k) {
                            acc |= static_cast<uint32_t>(arena.r8(ea + k)) << shift;
                            if (shift == 0u) {
                                st.r[r] = acc;
                                r = (r + 1u) & 31u;
                                acc = 0u;
                                shift = 24u;
                            } else {
                                shift -= 8u;
                            }
                        }
                        if (shift != 24u)
                            st.r[r] = acc;
                        break;
                    }
                    case 725: { // stswi
                        uint32_t ea = (ra == 0u) ? 0u : st.r[ra];
                        uint32_t n = (rb == 0u) ? 32u : rb;
                        uint32_t r = rd;
                        uint32_t shift = 24u;
                        for (uint32_t k = 0; k < n; ++k) {
                            arena.w8(ea + k, static_cast<uint8_t>((st.r[r] >> shift) & 0xFFu));
                            if (shift == 0u) {
                                r = (r + 1u) & 31u;
                                shift = 24u;
                            } else {
                                shift -= 8u;
                            }
                        }
                        break;
                    }
                    case 1014: { // dcbz (32-byte cache line zero)
                        uint32_t a = ea_x(ra, rb) & ~31u;
                        for (uint32_t k = 0; k < 32; k += 4)
                            arena.w32(a + k, 0);
                        break;
                    }
                    default: {
                        // Handle XO-form arithmetic (xo9 with optional OE bit)
                        switch (xo9) {
                        case 8: { // subfc
                            uint64_t r = uint64_t(~st.r[ra]) + st.r[rb] + 1u;
                            st.r[rd] = static_cast<uint32_t>(r);
                            set_xer_ca(st, (r >> 32) != 0);
                            if (oe) {
                                int32_t tmp;
                                set_xer_ov(st, __builtin_sub_overflow(
                                                   static_cast<int32_t>(st.r[rb]),
                                                   static_cast<int32_t>(st.r[ra]), &tmp));
                            }
                            if (rc_bit)
                                update_cr0(st, st.r[rd]);
                            break;
                        }
                        case 10: { // addc
                            uint64_t r = uint64_t(st.r[ra]) + st.r[rb];
                            st.r[rd] = static_cast<uint32_t>(r);
                            set_xer_ca(st, (r >> 32) != 0);
                            if (oe) {
                                int32_t tmp;
                                set_xer_ov(st, __builtin_add_overflow(
                                                   static_cast<int32_t>(st.r[ra]),
                                                   static_cast<int32_t>(st.r[rb]), &tmp));
                            }
                            if (rc_bit)
                                update_cr0(st, st.r[rd]);
                            break;
                        }
                        case 11: { // mulhwu
                            uint64_t p = uint64_t(st.r[ra]) * uint64_t(st.r[rb]);
                            st.r[rd] = static_cast<uint32_t>(p >> 32);
                            if (rc_bit)
                                update_cr0(st, st.r[rd]);
                            break;
                        }
                        case 40: { // subf
                            int32_t a = static_cast<int32_t>(st.r[rb]);
                            int32_t b = static_cast<int32_t>(st.r[ra]);
                            int32_t diff;
                            bool ov = __builtin_sub_overflow(a, b, &diff);
                            st.r[rd] = static_cast<uint32_t>(diff);
                            if (oe)
                                set_xer_ov(st, ov);
                            if (rc_bit)
                                update_cr0(st, st.r[rd]);
                            break;
                        }
                        case 75: { // mulhw
                            int64_t p = int64_t(static_cast<int32_t>(st.r[ra])) *
                                        int64_t(static_cast<int32_t>(st.r[rb]));
                            st.r[rd] = static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32);
                            if (rc_bit)
                                update_cr0(st, st.r[rd]);
                            break;
                        }
                        case 104: { // neg
                            int32_t v = static_cast<int32_t>(st.r[ra]);
                            bool ov = (v == std::numeric_limits<int32_t>::min());
                            st.r[rd] = static_cast<uint32_t>(-static_cast<uint32_t>(v));
                            if (oe)
                                set_xer_ov(st, ov);
                            if (rc_bit)
                                update_cr0(st, st.r[rd]);
                            break;
                        }
                        case 136: { // subfe
                            uint64_t r = uint64_t(~st.r[ra]) + st.r[rb] + (xer_ca(st) ? 1u : 0u);
                            st.r[rd] = static_cast<uint32_t>(r);
                            set_xer_ca(st, (r >> 32) != 0);
                            if (rc_bit)
                                update_cr0(st, st.r[rd]);
                            break;
                        }
                        case 138: { // adde
                            uint64_t r = uint64_t(st.r[ra]) + st.r[rb] + (xer_ca(st) ? 1u : 0u);
                            st.r[rd] = static_cast<uint32_t>(r);
                            set_xer_ca(st, (r >> 32) != 0);
                            if (rc_bit)
                                update_cr0(st, st.r[rd]);
                            break;
                        }
                        case 200: { // subfze
                            uint64_t r = uint64_t(~st.r[ra]) + (xer_ca(st) ? 1u : 0u);
                            st.r[rd] = static_cast<uint32_t>(r);
                            set_xer_ca(st, (r >> 32) != 0);
                            if (rc_bit)
                                update_cr0(st, st.r[rd]);
                            break;
                        }
                        case 202: { // addze
                            uint64_t r = uint64_t(st.r[ra]) + (xer_ca(st) ? 1u : 0u);
                            st.r[rd] = static_cast<uint32_t>(r);
                            set_xer_ca(st, (r >> 32) != 0);
                            if (rc_bit)
                                update_cr0(st, st.r[rd]);
                            break;
                        }
                        case 232: { // subfme
                            uint64_t r = uint64_t(~st.r[ra]) + 0xFFFFFFFFu + (xer_ca(st) ? 1u : 0u);
                            st.r[rd] = static_cast<uint32_t>(r);
                            set_xer_ca(st, (r >> 32) != 0);
                            if (rc_bit)
                                update_cr0(st, st.r[rd]);
                            break;
                        }
                        case 234: { // addme
                            uint64_t r = uint64_t(st.r[ra]) + 0xFFFFFFFFu + (xer_ca(st) ? 1u : 0u);
                            st.r[rd] = static_cast<uint32_t>(r);
                            set_xer_ca(st, (r >> 32) != 0);
                            if (rc_bit)
                                update_cr0(st, st.r[rd]);
                            break;
                        }
                        case 235: { // mullw
                            int64_t p = int64_t(static_cast<int32_t>(st.r[ra])) *
                                        int64_t(static_cast<int32_t>(st.r[rb]));
                            st.r[rd] = static_cast<uint32_t>(p);
                            if (oe)
                                set_xer_ov(st, p != int64_t(static_cast<int32_t>(st.r[rd])));
                            if (rc_bit)
                                update_cr0(st, st.r[rd]);
                            break;
                        }
                        case 266: { // add
                            int32_t sum;
                            bool ov = __builtin_add_overflow(static_cast<int32_t>(st.r[ra]),
                                                             static_cast<int32_t>(st.r[rb]), &sum);
                            st.r[rd] = static_cast<uint32_t>(sum);
                            if (oe)
                                set_xer_ov(st, ov);
                            if (rc_bit)
                                update_cr0(st, st.r[rd]);
                            break;
                        }
                        case 459: { // divwu
                            st.r[rd] = st.r[rb] ? (st.r[ra] / st.r[rb]) : 0u;
                            if (oe)
                                set_xer_ov(st, st.r[rb] == 0);
                            if (rc_bit)
                                update_cr0(st, st.r[rd]);
                            break;
                        }
                        case 491: { // divw
                            int32_t a = static_cast<int32_t>(st.r[ra]);
                            int32_t b = static_cast<int32_t>(st.r[rb]);
                            bool ov =
                                (b == 0) || (a == std::numeric_limits<int32_t>::min() && b == -1);
                            if (b == 0)
                                st.r[rd] = (a < 0) ? 0xFFFFFFFFu : 0u;
                            else if (a == std::numeric_limits<int32_t>::min() && b == -1)
                                st.r[rd] = 0xFFFFFFFFu;
                            else
                                st.r[rd] = static_cast<uint32_t>(a / b);
                            if (oe)
                                set_xer_ov(st, ov);
                            if (rc_bit)
                                update_cr0(st, st.r[rd]);
                            break;
                        }
                        default:
                            res.unsupported_insn = true;
                            res.bad_pc = pc;
                            res.bad_word = w;
                            res.error = "unsupported opcode 31 xo=" + std::to_string(xo);
                            return;
                        }
                        break;
                    }
                    }
                    break;
                }
                case 32: // lwz
                    st.r[rd] = arena.r32(ea_d(ra, sext16(w)));
                    break;
                case 33: { // lwzu
                    uint32_t a = st.r[ra] + static_cast<uint32_t>(sext16(w));
                    st.r[rd] = arena.r32(a);
                    st.r[ra] = a;
                    break;
                }
                case 34: // lbz
                    st.r[rd] = arena.r8(ea_d(ra, sext16(w)));
                    break;
                case 35: { // lbzu
                    uint32_t a = st.r[ra] + static_cast<uint32_t>(sext16(w));
                    st.r[rd] = arena.r8(a);
                    st.r[ra] = a;
                    break;
                }
                case 36: // stw
                    arena.w32(ea_d(ra, sext16(w)), st.r[rd]);
                    break;
                case 37: { // stwu
                    uint32_t a = st.r[ra] + static_cast<uint32_t>(sext16(w));
                    arena.w32(a, st.r[rd]);
                    st.r[ra] = a;
                    break;
                }
                case 38: // stb
                    arena.w8(ea_d(ra, sext16(w)), static_cast<uint8_t>(st.r[rd]));
                    break;
                case 39: { // stbu
                    uint32_t a = st.r[ra] + static_cast<uint32_t>(sext16(w));
                    arena.w8(a, static_cast<uint8_t>(st.r[rd]));
                    st.r[ra] = a;
                    break;
                }
                case 40: // lhz
                    st.r[rd] = arena.r16(ea_d(ra, sext16(w)));
                    break;
                case 41: { // lhzu
                    uint32_t a = st.r[ra] + static_cast<uint32_t>(sext16(w));
                    st.r[rd] = arena.r16(a);
                    st.r[ra] = a;
                    break;
                }
                case 42: // lha
                    st.r[rd] = static_cast<uint32_t>(
                        static_cast<int32_t>(static_cast<int16_t>(arena.r16(ea_d(ra, sext16(w))))));
                    break;
                case 43: { // lhau
                    uint32_t a = st.r[ra] + static_cast<uint32_t>(sext16(w));
                    st.r[rd] = static_cast<uint32_t>(
                        static_cast<int32_t>(static_cast<int16_t>(arena.r16(a))));
                    st.r[ra] = a;
                    break;
                }
                case 44: // sth
                    arena.w16(ea_d(ra, sext16(w)), static_cast<uint16_t>(st.r[rd]));
                    break;
                case 45: { // sthu
                    uint32_t a = st.r[ra] + static_cast<uint32_t>(sext16(w));
                    arena.w16(a, static_cast<uint16_t>(st.r[rd]));
                    st.r[ra] = a;
                    break;
                }
                case 46: { // lmw
                    uint32_t a = ea_d(ra, sext16(w));
                    for (uint32_t r = rd; r < 32; ++r, a += 4u)
                        st.r[r] = arena.r32(a);
                    break;
                }
                case 47: { // stmw
                    uint32_t a = ea_d(ra, sext16(w));
                    for (uint32_t r = rd; r < 32; ++r, a += 4u)
                        arena.w32(a, st.r[r]);
                    break;
                }
                case 48: { // lfs
                    const double value = f32_bits_to_f64(arena.r32(ea_d(ra, sext16(w))));
                    st.f[rd] = value;
                    st.ps1[rd] = value;
                    break;
                }
                case 49: { // lfsu
                    uint32_t a = st.r[ra] + static_cast<uint32_t>(sext16(w));
                    const double value = f32_bits_to_f64(arena.r32(a));
                    st.f[rd] = value;
                    st.ps1[rd] = value;
                    st.r[ra] = a;
                    break;
                }
                case 50: // lfd
                    st.f[rd] = u64_to_f64(arena.r64(ea_d(ra, sext16(w))));
                    break;
                case 51: { // lfdu
                    uint32_t a = st.r[ra] + static_cast<uint32_t>(sext16(w));
                    st.f[rd] = u64_to_f64(arena.r64(a));
                    st.r[ra] = a;
                    break;
                }
                case 52: // stfs
                    arena.w32(ea_d(ra, sext16(w)), f64_to_f32_bits(st.f[rd]));
                    break;
                case 53: { // stfsu
                    uint32_t a = st.r[ra] + static_cast<uint32_t>(sext16(w));
                    arena.w32(a, f64_to_f32_bits(st.f[rd]));
                    st.r[ra] = a;
                    break;
                }
                case 54: // stfd
                    arena.w64(ea_d(ra, sext16(w)), f64_to_u64(st.f[rd]));
                    break;
                case 55: { // stfdu
                    uint32_t a = st.r[ra] + static_cast<uint32_t>(sext16(w));
                    arena.w64(a, f64_to_u64(st.f[rd]));
                    st.r[ra] = a;
                    break;
                }
                case 56:   // psq_l
                case 57: { // psq_lu
                    bool upd = (op == 57);
                    uint32_t W = (w >> 15) & 1u;
                    uint32_t I = (w >> 12) & 7u;
                    int32_t d = sext12(w & 0xFFFu);
                    uint32_t addr = upd ? (st.r[ra] + static_cast<uint32_t>(d)) : ea_d(ra, d);
                    uint32_t gqr = st.gqr[I];
                    uint32_t ld_type = (gqr >> 16) & 7u;
                    uint32_t ld_scale = (gqr >> 24) & 63u;
                    uint32_t stride = 4;
                    st.f[rd] = ps_dequantize(arena, addr, ld_type, ld_scale, stride);
                    st.ps1[rd] =
                        W ? 1.0 : ps_dequantize(arena, addr + stride, ld_type, ld_scale, stride);
                    if (upd)
                        st.r[ra] = addr;
                    break;
                }
                case 60:   // psq_st
                case 61: { // psq_stu
                    bool upd = (op == 61);
                    uint32_t W = (w >> 15) & 1u;
                    uint32_t I = (w >> 12) & 7u;
                    int32_t d = sext12(w & 0xFFFu);
                    uint32_t addr = upd ? (st.r[ra] + static_cast<uint32_t>(d)) : ea_d(ra, d);
                    uint32_t gqr = st.gqr[I];
                    uint32_t st_type = gqr & 7u;
                    uint32_t st_scale = (gqr >> 8) & 63u;
                    uint32_t stride = 4;
                    ps_quantize(arena, addr, st.f[rd], st_type, st_scale, stride);
                    if (!W)
                        ps_quantize(arena, addr + stride, st.ps1[rd], st_type, st_scale, stride);
                    if (upd)
                        st.r[ra] = addr;
                    break;
                }
                case 59: { // Single-precision FP
                    uint32_t xo5 = (w >> 1) & 31u;
                    uint32_t rc_f = (w >> 6) & 31u;
                    float r = 0.0f;
                    switch (xo5) {
                    case 18:
                        r = static_cast<float>(st.f[ra] / st.f[rb]);
                        break;
                    case 20:
                        r = static_cast<float>(st.f[ra] - st.f[rb]);
                        break;
                    case 21:
                        r = static_cast<float>(st.f[ra] + st.f[rb]);
                        break;
                    case 22:
                        r = static_cast<float>(std::sqrt(st.f[rb]));
                        break;
                    case 24:
                        r = static_cast<float>(1.0 / st.f[rb]);
                        break;
                    case 25:
                        r = static_cast<float>(st.f[ra] * st.f[rc_f]);
                        break;
                    case 28:
                        r = static_cast<float>(std::fma(st.f[ra], st.f[rc_f], -st.f[rb]));
                        break;
                    case 29:
                        r = static_cast<float>(std::fma(st.f[ra], st.f[rc_f], st.f[rb]));
                        break;
                    case 30:
                        r = static_cast<float>(-std::fma(st.f[ra], st.f[rc_f], -st.f[rb]));
                        break;
                    case 31:
                        r = static_cast<float>(-std::fma(st.f[ra], st.f[rc_f], st.f[rb]));
                        break;
                    default:
                        res.unsupported_insn = true;
                        res.bad_pc = pc;
                        res.bad_word = w;
                        res.error = "unsupported opcode 59";
                        return;
                    }
                    st.f[rd] = static_cast<double>(r);
                    st.ps1[rd] = static_cast<double>(r);
                    break;
                }
                case 63: { // Double-precision FP & FPSCR
                    uint32_t xo5 = (w >> 1) & 31u;
                    uint32_t xo10 = (w >> 1) & 1023u;
                    uint32_t rc_f = (w >> 6) & 31u;
                    if (xo10 == 0 || xo10 == 32) { // fcmpu / fcmpo
                        set_cr_f(st, rd >> 2, st.f[ra], st.f[rb]);
                    } else if (xo10 == 12) { // frsp
                        float f = static_cast<float>(st.f[rb]);
                        st.f[rd] = static_cast<double>(f);
                        st.ps1[rd] = static_cast<double>(f);
                    } else if (xo10 == 14) { // fctiw
                        int32_t iv = ppc_fctiw(st.f[rb]);
                        uint64_t u = 0xFFF8000000000000ull | static_cast<uint32_t>(iv);
                        st.f[rd] = u64_to_f64(u);
                    } else if (xo10 == 15) { // fctiwz
                        int32_t iv = ppc_fctiwz(st.f[rb]);
                        uint64_t u = 0xFFF8000000000000ull | static_cast<uint32_t>(iv);
                        st.f[rd] = u64_to_f64(u);
                    } else if (xo10 == 40) { // fneg
                        st.f[rd] = -st.f[rb];
                    } else if (xo10 == 72) { // fmr
                        st.f[rd] = st.f[rb];
                    } else if (xo10 == 136) { // fnabs
                        st.f[rd] = -std::fabs(st.f[rb]);
                    } else if (xo10 == 264) { // fabs
                        st.f[rd] = std::fabs(st.f[rb]);
                    } else if (xo10 == 583) { // mffs
                        st.f[rd] = u64_to_f64(uint64_t(st.fpscr));
                    } else if (xo10 == 711) { // mtfsf
                        st.fpscr = static_cast<uint32_t>(f64_to_u64(st.f[rb]));
                    } else if (xo10 == 134 || xo10 == 38 || xo10 == 70 || xo10 == 64) {
                        // mtfsfi / mtfsb1 / mtfsb0 / mcrfs (no-op for standard FP)
                    } else {
                        switch (xo5) {
                        case 18:
                            st.f[rd] = st.f[ra] / st.f[rb];
                            break;
                        case 20:
                            st.f[rd] = st.f[ra] - st.f[rb];
                            break;
                        case 21:
                            st.f[rd] = st.f[ra] + st.f[rb];
                            break;
                        case 22:
                            st.f[rd] = std::sqrt(st.f[rb]);
                            break;
                        case 23:
                            st.f[rd] = (st.f[ra] >= 0.0) ? st.f[rc_f] : st.f[rb];
                            break;
                        case 25:
                            st.f[rd] = st.f[ra] * st.f[rc_f];
                            break;
                        case 26:
                            st.f[rd] = 1.0 / std::sqrt(st.f[rb]);
                            break;
                        case 28:
                            st.f[rd] = std::fma(st.f[ra], st.f[rc_f], -st.f[rb]);
                            break;
                        case 29:
                            st.f[rd] = std::fma(st.f[ra], st.f[rc_f], st.f[rb]);
                            break;
                        case 30:
                            st.f[rd] = -std::fma(st.f[ra], st.f[rc_f], -st.f[rb]);
                            break;
                        case 31:
                            st.f[rd] = -std::fma(st.f[ra], st.f[rc_f], st.f[rb]);
                            break;
                        default:
                            res.unsupported_insn = true;
                            res.bad_pc = pc;
                            res.bad_word = w;
                            res.error = "unsupported opcode 63";
                            return;
                        }
                    }
                    break;
                }
                default:
                    res.unsupported_insn = true;
                    res.bad_pc = pc;
                    res.bad_word = w;
                    res.error = "unsupported primary opcode " + std::to_string(op);
                    return;
                }
                st.pc = next_pc;
            }
        },
        fault_addr);

    if (!no_fault) {
        res.faulted = true;
        res.fault_addr = fault_addr;
        res.error = "memory fault in PPC VM";
        return res;
    }
    res.ok = !res.timed_out && !res.unsupported_insn && !res.faulted;
    return res;
}

bool PPCVM::has_liveout_f1_return(const GuestArena& arena, uint32_t entry, uint32_t span_end) {
    if (span_end <= entry || ((span_end - entry) & 3u) != 0)
        return false;
    const uint32_t n = (span_end - entry) / 4u;
    for (uint32_t i = 0; i < n; ++i) {
        uint32_t pc = entry + i * 4u;
        if (!arena.is_mapped(pc))
            break;
        if (arena.r32(pc) != 0x4E800020u) // blr
            continue;
        bool f1_read = false;
        const uint32_t stop = (i > 10u) ? (i - 10u) : 0u;
        for (uint32_t k = i; k > stop; --k) {
            uint32_t wk = arena.r32(entry + (k - 1u) * 4u);
            uint32_t op = wk >> 26;
            uint32_t rd = (wk >> 21) & 31u;
            uint32_t ra = (wk >> 16) & 31u;
            uint32_t rb = (wk >> 11) & 31u;
            uint32_t rc = (wk >> 6) & 31u;
            if (op == 18u)
                break;
            if (op == 19u && (((wk >> 1) & 1023u) == 16u || ((wk >> 1) & 1023u) == 528u))
                break;
            bool is_f_write = (op == 48u || op == 49u || op == 50u || op == 51u || op == 56u ||
                               op == 57u || op == 59u || op == 63u || op == 4u) &&
                              rd == 1u;
            if (op == 31u && rd == 1u) {
                uint32_t xo = (wk >> 1) & 1023u;
                if (xo == 535u || xo == 567u || xo == 599u || xo == 631u)
                    is_f_write = true;
            }
            if (op == 63u) {
                uint32_t xo10 = (wk >> 1) & 1023u;
                if (xo10 == 0u || xo10 == 32u || xo10 == 38u || xo10 == 64u || xo10 == 70u ||
                    xo10 == 134u || xo10 == 711u)
                    is_f_write = false;
            }
            if (op == 4u) {
                uint32_t xo10 = (wk >> 1) & 1023u;
                if (xo10 == 0u || xo10 == 32u || xo10 == 64u || xo10 == 96u)
                    is_f_write = false;
            }
            if (is_f_write) {
                if (!f1_read)
                    return true;
                break;
            }
            if ((op == 52u || op == 53u || op == 54u || op == 55u || op == 60u || op == 61u) &&
                rd == 1u) {
                f1_read = true;
            } else if (op == 31u && rd == 1u) {
                uint32_t xo = (wk >> 1) & 1023u;
                if (xo == 663u || xo == 695u || xo == 727u || xo == 759u || xo == 983u)
                    f1_read = true;
            } else if ((op == 59u || op == 63u || op == 4u) && (ra == 1u || rb == 1u || rc == 1u)) {
                f1_read = true;
            }
        }
    }
    return false;
}

MinArgCounts PPCVM::infer_min_arg_counts(const GuestArena& arena, uint32_t entry,
                                         uint32_t span_end) {
    MinArgCounts result{};
    if (span_end <= entry || ((span_end - entry) & 3u) != 0)
        return result;
    const uint32_t n = (span_end - entry) / 4u;
    if (n == 0 || n > 16384u)
        return result;

    std::vector<uint32_t> words(n);
    for (uint32_t i = 0; i < n; ++i) {
        uint32_t pc = entry + i * 4u;
        if (!arena.is_mapped(pc))
            return result;
        words[i] = arena.r32(pc);
    }

    // Pre-scan prologue for variadic function save areas so printf/format functions never
    // false-positive:
    // 1. A branch testing CR1 bit 6 (bi == 6, PPC32 EABI variadic FP-args flag) before CR1 is
    //    written.
    // 2. Contiguous stw rK..r10 (at least 3 consecutive GPRs ending at r10) into consecutive
    //    4-byte offsets of r1, or contiguous stfd fK..f8 (at least 4 consecutive FPRs ending at f8)
    //    into consecutive 8-byte offsets of r1, before the first call.
    bool is_variadic = false;
    std::vector<uint8_t> variadic_save_insn(n, 0);
    {
        bool cr1_written = false;
        int32_t gpr_store_off[11];
        int32_t gpr_store_idx[11];
        int32_t fpr_store_off[9];
        int32_t fpr_store_idx[9];
        for (int r = 0; r < 11; ++r) {
            gpr_store_off[r] = 0;
            gpr_store_idx[r] = -1;
        }
        for (int f = 0; f < 9; ++f) {
            fpr_store_off[f] = 0;
            fpr_store_idx[f] = -1;
        }
        const uint32_t scan_limit = (n < 64u) ? n : 64u;
        for (uint32_t i = 0; i < scan_limit; ++i) {
            uint32_t w = words[i];
            uint32_t op = w >> 26;
            uint32_t rd = (w >> 21) & 31u;
            uint32_t ra = (w >> 16) & 31u;
            if (op == 18u && (w & 1u)) // bl
                break;
            if (op == 19u && ((w >> 1) & 1023u) == 528u && (w & 1u)) // bctrl
                break;
            if (op == 16u) { // bc / bcl
                uint32_t bo = rd;
                uint32_t bi = ra;
                if (((bo & 0x10u) == 0u) && bi == 6u && !cr1_written)
                    is_variadic = true;
            } else if (op == 10u || op == 11u) { // cmplwi / cmpwi
                if (((w >> 23) & 7u) == 1u)
                    cr1_written = true;
            } else if (op == 31u) {
                uint32_t xo = (w >> 1) & 1023u;
                if ((xo == 0u || xo == 32u || xo == 512u) && ((w >> 23) & 7u) == 1u)
                    cr1_written = true;
                else if (xo == 144u && (((w >> 12) & 0x40u) != 0u))
                    cr1_written = true;
            } else if (op == 19u) {
                uint32_t xo = (w >> 1) & 1023u;
                if (xo == 0u && ((w >> 23) & 7u) == 1u)
                    cr1_written = true;
                else if ((xo == 33u || xo == 129u || xo == 193u || xo == 225u || xo == 257u ||
                          xo == 289u || xo == 417u || xo == 449u) &&
                         (rd >> 2) == 1u)
                    cr1_written = true;
            } else if (op == 63u) {
                uint32_t xo10 = (w >> 1) & 1023u;
                if ((xo10 == 0u || xo10 == 32u || xo10 == 64u) && ((w >> 23) & 7u) == 1u)
                    cr1_written = true;
                else if (w & 1u)
                    cr1_written = true;
            } else if ((op == 59u || op == 4u) && (w & 1u)) {
                cr1_written = true;
            } else if (op == 36u && ra == 1u && rd >= 3u && rd <= 10u) { // stw r3..r10, d(r1)
                if (gpr_store_idx[rd] < 0) {
                    gpr_store_idx[rd] = static_cast<int32_t>(i);
                    gpr_store_off[rd] = sext16(w);
                }
            } else if (op == 54u && ra == 1u && rd >= 1u && rd <= 8u) { // stfd f1..f8, d(r1)
                if (fpr_store_idx[rd] < 0) {
                    fpr_store_idx[rd] = static_cast<int32_t>(i);
                    fpr_store_off[rd] = sext16(w);
                }
            }
        }
        if (gpr_store_idx[10] >= 0) {
            int run_start = 10;
            while (run_start > 3 && gpr_store_idx[run_start - 1] >= 0 &&
                   gpr_store_off[run_start - 1] + 4 == gpr_store_off[run_start]) {
                --run_start;
            }
            if (10 - run_start + 1 >= 3 || (is_variadic && run_start <= 10)) {
                is_variadic = true;
                for (int r = run_start; r <= 10; ++r)
                    variadic_save_insn[static_cast<uint32_t>(gpr_store_idx[r])] = 1;
            }
        }
        if (fpr_store_idx[8] >= 0) {
            int run_start = 8;
            while (run_start > 1 && fpr_store_idx[run_start - 1] >= 0 &&
                   fpr_store_off[run_start - 1] + 8 == fpr_store_off[run_start]) {
                --run_start;
            }
            if (8 - run_start + 1 >= 4 || (is_variadic && run_start <= 8)) {
                is_variadic = true;
                for (int f = run_start; f <= 8; ++f)
                    variadic_save_insn[static_cast<uint32_t>(fpr_store_idx[f])] = 1;
            }
        }
    }

    struct InsnRW {
        uint32_t read_gpr = 0;
        uint32_t write_gpr = 0;
        uint32_t read_fpr = 0;
        uint32_t write_fpr = 0;
        int32_t sp_adjust = 0;
        bool sp_clobber = false;
        bool is_stack_int_load = false;
        bool is_stack_store = false;
        int32_t stack_disp = 0;
    };

    auto decode_rw = [&](uint32_t idx) -> InsnRW {
        InsnRW rw{};
        const uint32_t w = words[idx];
        const uint32_t op = w >> 26;
        const uint32_t rd = (w >> 21) & 31u;
        const uint32_t ra = (w >> 16) & 31u;
        const uint32_t rb = (w >> 11) & 31u;
        const uint32_t rc = (w >> 6) & 31u;
        const bool skip_var = variadic_save_insn[idx] != 0;

        auto rd_g = [&](uint32_t r) { rw.read_gpr |= (1u << r); };
        auto wr_g = [&](uint32_t r) { rw.write_gpr |= (1u << r); };
        auto rd_f = [&](uint32_t f) { rw.read_fpr |= (1u << f); };
        auto wr_f = [&](uint32_t f) { rw.write_fpr |= (1u << f); };

        switch (op) {
        case 3: // twi
            rd_g(ra);
            break;
        case 4: { // Paired Singles
            uint32_t xo5 = (w >> 1) & 31u;
            uint32_t xo10 = (w >> 1) & 1023u;
            if (xo10 == 0u || xo10 == 32u || xo10 == 64u || xo10 == 96u) {
                rd_f(ra);
                rd_f(rb);
            } else if (xo10 == 40u || xo10 == 72u || xo10 == 136u || xo10 == 264u) {
                rd_f(rb);
                wr_f(rd);
            } else if (xo10 == 528u || xo10 == 560u || xo10 == 592u || xo10 == 624u) {
                rd_f(ra);
                rd_f(rb);
                wr_f(rd);
            } else if (xo10 == 6u || xo10 == 38u) { // psq_lx / psq_lux
                if (xo10 == 38u || ra != 0u)
                    rd_g(ra);
                rd_g(rb);
                wr_f(rd);
                if (xo10 == 38u)
                    wr_g(ra);
            } else if (xo10 == 7u || xo10 == 39u) { // psq_stx / psq_stux
                if (xo10 == 39u || ra != 0u)
                    rd_g(ra);
                rd_g(rb);
                rd_f(rd);
                if (xo10 == 39u)
                    wr_g(ra);
            } else if (xo5 == 10u || xo5 == 11u) { // ps_sum0 / ps_sum1
                rd_f(ra);
                rd_f(rb);
                if (rc != rd)
                    rd_f(rc);
                wr_f(rd);
            } else if (xo5 == 14u || xo5 == 15u || xo5 == 23u || xo5 == 28u || xo5 == 29u ||
                       xo5 == 30u || xo5 == 31u) {
                rd_f(ra);
                rd_f(rb);
                rd_f(rc);
                wr_f(rd);
            } else if (xo5 == 12u || xo5 == 13u || xo5 == 25u) {
                rd_f(ra);
                rd_f(rc);
                wr_f(rd);
            } else if (xo5 == 18u || xo5 == 20u || xo5 == 21u) {
                rd_f(ra);
                rd_f(rb);
                wr_f(rd);
            } else if (xo5 == 24u || xo5 == 26u) {
                rd_f(rb);
                wr_f(rd);
            }
            break;
        }
        case 7:  // mulli
        case 8:  // subfic
        case 12: // addic
        case 13: // addic.
            rd_g(ra);
            wr_g(rd);
            break;
        case 10: // cmplwi
        case 11: // cmpwi
            rd_g(ra);
            break;
        case 14: // addi
        case 15: // addis
            if (ra != 0u)
                rd_g(ra);
            wr_g(rd);
            if (op == 14u && rd == 1u && ra == 1u)
                rw.sp_adjust = sext16(w);
            else if (rd == 1u)
                rw.sp_clobber = true;
            break;
        case 20: // rlwimi (GHS uses this to populate a bitfield in an uninitialized scratch reg)
            rd_g(rd);
            wr_g(ra);
            break;
        case 21: // rlwinm
            rd_g(rd);
            wr_g(ra);
            break;
        case 23: // rlwnm
            rd_g(rd);
            rd_g(rb);
            wr_g(ra);
            break;
        case 24: // ori
        case 25: // oris
        case 26: // xori
        case 27: // xoris
        case 28: // andi.
        case 29: // andis.
            if (w != 0x60000000u) {
                rd_g(rd);
                wr_g(ra);
            }
            break;
        case 31: {
            uint32_t xo = (w >> 1) & 1023u;
            uint32_t xo_base = xo & ~512u;           // strip OE bit for ALU ops
            if (xo == 0u || xo == 32u || xo == 4u) { // cmp, cmpl, tw
                rd_g(ra);
                rd_g(rb);
            } else if (xo == 19u || xo == 339u || xo == 371u) { // mfcr, mfspr, mftb
                wr_g(rd);
            } else if (xo == 144u || xo == 467u) { // mtcrf, mtspr
                rd_g(rd);
            } else if (xo == 512u || xo == 598u || xo == 854u) { // mcrxr, sync, eieio
                // no GPR/FPR
            } else if (xo == 54u || xo == 86u || xo == 246u || xo == 278u || xo == 470u ||
                       xo == 982u || xo == 1014u) { // cache ops
                if (ra != 0u)
                    rd_g(ra);
                rd_g(rb);
            } else if (xo == 20u || xo == 23u || xo == 87u || xo == 279u || xo == 343u ||
                       xo == 534u || xo == 790u) { // lwarx, lwzx, lbzx, lhzx, lhax, lwbrx, lhbrx
                if (ra != 0u)
                    rd_g(ra);
                rd_g(rb);
                wr_g(rd);
            } else if (xo == 55u || xo == 119u || xo == 311u || xo == 375u) { // indexed load+update
                rd_g(ra);
                rd_g(rb);
                wr_g(rd);
                wr_g(ra);
            } else if (xo == 150u || xo == 151u || xo == 215u || xo == 407u || xo == 662u ||
                       xo == 918u) { // stwcx., stwx, stbx, sthx, stwbrx, sthbrx
                rd_g(rd);
                if (ra != 0u)
                    rd_g(ra);
                rd_g(rb);
            } else if (xo == 183u || xo == 247u || xo == 439u) { // stwux, stbux, sthux
                rd_g(rd);
                rd_g(ra);
                rd_g(rb);
                wr_g(ra);
            } else if (xo == 535u || xo == 599u) { // lfsx, lfdx
                if (ra != 0u)
                    rd_g(ra);
                rd_g(rb);
                wr_f(rd);
            } else if (xo == 567u || xo == 631u) { // lfsux, lfdux
                rd_g(ra);
                rd_g(rb);
                wr_g(ra);
                wr_f(rd);
            } else if (xo == 663u || xo == 727u || xo == 983u) { // stfsx, stfdx, stfiwx
                rd_f(rd);
                if (ra != 0u)
                    rd_g(ra);
                rd_g(rb);
            } else if (xo == 695u || xo == 759u) { // stfsux, stfdux
                rd_f(rd);
                rd_g(ra);
                rd_g(rb);
                wr_g(ra);
            } else if (xo == 316u && rd == rb) { // xor rA, rS, rS (zeroing idiom)
                wr_g(ra);
            } else if (xo == 444u && rd == rb && rd == ra) { // mr rX, rX (nop)
                // no-op
            } else if (xo == 24u || xo == 28u || xo == 60u || xo == 124u || xo == 284u ||
                       xo == 316u || xo == 412u || xo == 444u || xo == 476u || xo == 536u ||
                       xo == 792u) { // logical & register shifts
                rd_g(rd);
                rd_g(rb);
                wr_g(ra);
            } else if (xo == 26u || xo == 824u || xo == 922u || xo == 954u) { // cntlzw, srawi, ext*
                rd_g(rd);
                wr_g(ra);
            } else if (xo == 533u) { // lswx
                if (ra != 0u)
                    rd_g(ra);
                rd_g(rb);
                wr_g(rd);
            } else if (xo == 597u) { // lswi
                if (ra != 0u)
                    rd_g(ra);
                uint32_t nb = (rb == 0u) ? 32u : rb;
                uint32_t nregs = (nb + 3u) / 4u;
                for (uint32_t k = 0; k < nregs; ++k)
                    wr_g((rd + k) & 31u);
            } else if (xo == 661u) { // stswx
                rd_g(rd);
                if (ra != 0u)
                    rd_g(ra);
                rd_g(rb);
            } else if (xo == 725u) { // stswi
                if (ra != 0u)
                    rd_g(ra);
                uint32_t nb = (rb == 0u) ? 32u : rb;
                uint32_t nregs = (nb + 3u) / 4u;
                for (uint32_t k = 0; k < nregs; ++k)
                    rd_g((rd + k) & 31u);
            } else if (xo_base == 40u && ra == rb) { // subf rD, rA, rA (zeroing idiom)
                wr_g(rd);
            } else if (xo_base == 104u || xo_base == 200u || xo_base == 202u || xo_base == 232u ||
                       xo_base == 234u) { // neg, subfze, addze, subfme, addme
                rd_g(ra);
                wr_g(rd);
            } else if (xo_base == 8u || xo_base == 10u || xo_base == 11u || xo_base == 40u ||
                       xo_base == 75u || xo_base == 136u || xo_base == 138u || xo_base == 235u ||
                       xo_base == 266u || xo_base == 459u || xo_base == 491u) {
                rd_g(ra);
                rd_g(rb);
                wr_g(rd);
            }
            if (rw.write_gpr & (1u << 1))
                rw.sp_clobber = true;
            break;
        }
        case 32: // lwz
        case 34: // lbz
        case 40: // lhz
        case 42: // lha
            if (ra != 0u)
                rd_g(ra);
            wr_g(rd);
            if (ra == 1u) {
                rw.is_stack_int_load = true;
                rw.stack_disp = sext16(w);
            }
            if (rd == 1u)
                rw.sp_clobber = true;
            break;
        case 33: // lwzu
        case 35: // lbzu
        case 41: // lhzu
        case 43: // lhau
            rd_g(ra);
            wr_g(rd);
            wr_g(ra);
            if (ra == 1u) {
                rw.is_stack_int_load = true;
                rw.stack_disp = sext16(w);
                rw.sp_adjust = sext16(w);
            }
            if (rd == 1u)
                rw.sp_clobber = true;
            break;
        case 36: // stw
        case 38: // stb
        case 44: // sth
            if (!skip_var)
                rd_g(rd);
            if (ra != 0u)
                rd_g(ra);
            if (ra == 1u) {
                rw.is_stack_store = true;
                rw.stack_disp = sext16(w);
            }
            break;
        case 37: // stwu
        case 39: // stbu
        case 45: // sthu
            if (!skip_var)
                rd_g(rd);
            rd_g(ra);
            wr_g(ra);
            if (ra == 1u)
                rw.sp_adjust = sext16(w);
            break;
        case 46: // lmw
            if (ra != 0u)
                rd_g(ra);
            for (uint32_t r = rd; r < 32u; ++r)
                wr_g(r);
            if (rw.write_gpr & (1u << 1))
                rw.sp_clobber = true;
            break;
        case 47: // stmw
            if (ra != 0u)
                rd_g(ra);
            for (uint32_t r = rd; r < 32u; ++r)
                rd_g(r);
            break;
        case 48: // lfs
        case 50: // lfd
            if (ra != 0u)
                rd_g(ra);
            wr_f(rd);
            break;
        case 49: // lfsu
        case 51: // lfdu
            rd_g(ra);
            wr_g(ra);
            wr_f(rd);
            if (ra == 1u)
                rw.sp_adjust = sext16(w);
            break;
        case 52: // stfs
        case 54: // stfd
            if (!skip_var)
                rd_f(rd);
            if (ra != 0u)
                rd_g(ra);
            break;
        case 53: // stfsu
        case 55: // stfdu
            if (!skip_var)
                rd_f(rd);
            rd_g(ra);
            wr_g(ra);
            if (ra == 1u)
                rw.sp_adjust = sext16(w);
            break;
        case 56: // psq_l
        case 57: // psq_lu
            if (op == 57u || ra != 0u)
                rd_g(ra);
            wr_f(rd);
            if (op == 57u) {
                wr_g(ra);
                if (ra == 1u)
                    rw.sp_adjust = sext12(w & 0xFFFu);
            }
            break;
        case 60: // psq_st
        case 61: // psq_stu
            rd_f(rd);
            if (op == 61u || ra != 0u)
                rd_g(ra);
            if (op == 61u) {
                wr_g(ra);
                if (ra == 1u)
                    rw.sp_adjust = sext12(w & 0xFFFu);
            }
            break;
        case 59: { // Single-precision FP
            uint32_t xo5 = (w >> 1) & 31u;
            if (xo5 == 18u || xo5 == 20u || xo5 == 21u) {
                rd_f(ra);
                rd_f(rb);
                wr_f(rd);
            } else if (xo5 == 22u || xo5 == 24u) {
                rd_f(rb);
                wr_f(rd);
            } else if (xo5 == 25u) {
                rd_f(ra);
                rd_f(rc);
                wr_f(rd);
            } else if (xo5 == 28u || xo5 == 29u || xo5 == 30u || xo5 == 31u) {
                rd_f(ra);
                rd_f(rb);
                rd_f(rc);
                wr_f(rd);
            }
            break;
        }
        case 63: { // Double-precision FP
            uint32_t xo5 = (w >> 1) & 31u;
            uint32_t xo10 = (w >> 1) & 1023u;
            if (xo10 == 0u || xo10 == 32u) {
                rd_f(ra);
                rd_f(rb);
            } else if (xo10 == 12u || xo10 == 14u || xo10 == 15u || xo10 == 40u || xo10 == 72u ||
                       xo10 == 136u || xo10 == 264u) {
                rd_f(rb);
                wr_f(rd);
            } else if (xo10 == 583u) { // mffs
                wr_f(rd);
            } else if (xo10 == 711u) { // mtfsf
                rd_f(rb);
            } else if (xo10 == 38u || xo10 == 64u || xo10 == 70u || xo10 == 134u) {
                // FPSCR/CR only
            } else if (xo5 == 18u || xo5 == 20u || xo5 == 21u) {
                rd_f(ra);
                rd_f(rb);
                wr_f(rd);
            } else if (xo5 == 22u || xo5 == 26u) {
                rd_f(rb);
                wr_f(rd);
            } else if (xo5 == 25u) {
                rd_f(ra);
                rd_f(rc);
                wr_f(rd);
            } else if (xo5 == 23u || xo5 == 28u || xo5 == 29u || xo5 == 30u || xo5 == 31u) {
                rd_f(ra);
                rd_f(rb);
                rd_f(rc);
                wr_f(rd);
            }
            break;
        }
        default:
            break;
        }
        return rw;
    };

    // Forward must-unwritten dataflow (intersection at join points) so correlated branches with
    // uninitialized locals never cause false positives.
    struct ArgFact {
        uint8_t unwritten_gpr = 0xFFu;      // bit k => r(3+k) unwritten on all paths so far
        uint8_t unwritten_fpr = 0xFFu;      // bit k => f(1+k) unwritten on all paths so far
        uint16_t unwritten_stack = 0xFFFFu; // bit k => [entry_sp+8+4k] unwritten on all paths
        bool sp_known = true;
        int32_t sp_delta = 0;

        bool operator==(const ArgFact& o) const {
            return unwritten_gpr == o.unwritten_gpr && unwritten_fpr == o.unwritten_fpr &&
                   unwritten_stack == o.unwritten_stack && sp_known == o.sp_known &&
                   (!sp_known || sp_delta == o.sp_delta);
        }
        bool operator!=(const ArgFact& o) const { return !(*this == o); }
    };

    auto intersect_arg = [](const ArgFact& a, const ArgFact& b) -> ArgFact {
        ArgFact out;
        out.unwritten_gpr = static_cast<uint8_t>(a.unwritten_gpr & b.unwritten_gpr);
        out.unwritten_fpr = static_cast<uint8_t>(a.unwritten_fpr & b.unwritten_fpr);
        out.unwritten_stack = static_cast<uint16_t>(a.unwritten_stack & b.unwritten_stack);
        out.sp_known = a.sp_known && b.sp_known && (a.sp_delta == b.sp_delta);
        out.sp_delta = out.sp_known ? a.sp_delta : 0;
        return out;
    };

    std::vector<uint8_t> visited(n, 0);
    std::vector<ArgFact> in_state(n);
    std::vector<uint32_t> worklist;
    worklist.reserve(n);

    auto push_edge = [&](uint32_t next_idx, const ArgFact& edge_state) {
        if (next_idx >= n)
            return;
        if (!visited[next_idx]) {
            visited[next_idx] = 1;
            in_state[next_idx] = edge_state;
            worklist.push_back(next_idx);
        } else {
            ArgFact joined = intersect_arg(in_state[next_idx], edge_state);
            if (joined != in_state[next_idx]) {
                in_state[next_idx] = joined;
                worklist.push_back(next_idx);
            }
        }
    };

    push_edge(0u, ArgFact{});

    while (!worklist.empty()) {
        uint32_t idx = worklist.back();
        worklist.pop_back();
        ArgFact st = in_state[idx];
        uint32_t w = words[idx];
        uint32_t op = w >> 26;
        bool lk = (w & 1u) != 0u;
        uint32_t bo = (w >> 21) & 31u;

        if (op == 18u) { // b / bl
            int32_t li = sext26(w & 0x03FFFFFCu);
            bool aa = (w & 2u) != 0u;
            uint32_t target =
                aa ? static_cast<uint32_t>(li) : (entry + idx * 4u + static_cast<uint32_t>(li));
            if (lk) {
                st.unwritten_gpr = 0;
                st.unwritten_fpr = 0;
                push_edge(idx + 1u, st);
            } else if (target >= entry && target < span_end && ((target - entry) & 3u) == 0u) {
                push_edge((target - entry) / 4u, st);
            }
            continue;
        }
        if (op == 16u) { // bc / bcl
            int32_t bd = sext16(w & 0xFFFCu);
            bool aa = (w & 2u) != 0u;
            uint32_t target =
                aa ? static_cast<uint32_t>(bd) : (entry + idx * 4u + static_cast<uint32_t>(bd));
            bool target_in_span =
                target >= entry && target < span_end && ((target - entry) & 3u) == 0u;
            bool uncond = (bo & 0x14u) == 0x14u;
            ArgFact fall_st = st;
            if (lk) {
                fall_st.unwritten_gpr = 0;
                fall_st.unwritten_fpr = 0;
            }
            if (lk || !uncond)
                push_edge(idx + 1u, fall_st);
            if (target_in_span)
                push_edge((target - entry) / 4u, st);
            continue;
        }
        if (op == 19u && ((w >> 1) & 1023u) == 16u) { // bclr / blr
            bool uncond = (bo & 0x14u) == 0x14u;
            if (lk) {
                st.unwritten_gpr = 0;
                st.unwritten_fpr = 0;
            }
            if (lk || !uncond)
                push_edge(idx + 1u, st);
            continue;
        }
        if (op == 19u && ((w >> 1) & 1023u) == 528u) { // bcctr / bctr / bctrl
            bool uncond = (bo & 0x14u) == 0x14u;
            if (lk) {
                st.unwritten_gpr = 0;
                st.unwritten_fpr = 0;
            }
            if (lk || !uncond)
                push_edge(idx + 1u, st);
            continue;
        }
        if (op == 17u) { // sc
            st.unwritten_gpr = 0;
            st.unwritten_fpr = 0;
            push_edge(idx + 1u, st);
            continue;
        }
        if (op == 31u && ((w >> 1) & 1023u) == 4u && bo == 31u) { // unconditional trap
            continue;
        }

        InsnRW rw = decode_rw(idx);
        st.unwritten_gpr &= static_cast<uint8_t>(~((rw.write_gpr >> 3) & 0xFFu));
        st.unwritten_fpr &= static_cast<uint8_t>(~((rw.write_fpr >> 1) & 0xFFu));
        if (rw.is_stack_store && st.sp_known) {
            int32_t entry_off = st.sp_delta + rw.stack_disp;
            if (entry_off >= 8 &&
                entry_off < 8 + static_cast<int32_t>(4u * CallEvent::MAX_STACK_ARGS)) {
                uint32_t slot = static_cast<uint32_t>(entry_off - 8) / 4u;
                st.unwritten_stack &= static_cast<uint16_t>(~(1u << slot));
            }
        }
        if (rw.sp_clobber) {
            st.sp_known = false;
            st.sp_delta = 0;
        } else if (rw.sp_adjust != 0 && st.sp_known) {
            st.sp_delta += rw.sp_adjust;
        }
        push_edge(idx + 1u, st);
    }

    uint8_t used_gpr = 0;
    uint8_t used_fpr = 0;
    uint16_t used_stack = 0;
    for (uint32_t idx = 0; idx < n; ++idx) {
        if (!visited[idx])
            continue;
        const ArgFact& st = in_state[idx];
        InsnRW rw = decode_rw(idx);
        used_gpr |= static_cast<uint8_t>(((rw.read_gpr >> 3) & 0xFFu) & st.unwritten_gpr);
        used_fpr |= static_cast<uint8_t>(((rw.read_fpr >> 1) & 0xFFu) & st.unwritten_fpr);
        if (!is_variadic && rw.is_stack_int_load && st.sp_known) {
            int32_t entry_off = st.sp_delta + rw.stack_disp;
            if (entry_off >= 8 &&
                entry_off < 8 + static_cast<int32_t>(4u * CallEvent::MAX_STACK_ARGS)) {
                uint32_t slot = static_cast<uint32_t>(entry_off - 8) / 4u;
                if (st.unwritten_stack & (1u << slot))
                    used_stack |= static_cast<uint16_t>(1u << slot);
            }
        }
    }

    for (uint8_t k = 0; k < 8u; ++k) {
        if (used_gpr & (1u << k))
            result.min_gpr = static_cast<uint8_t>(k + 1u);
        if (used_fpr & (1u << k))
            result.min_fpr = static_cast<uint8_t>(k + 1u);
    }
    for (uint8_t k = 0; k < CallEvent::MAX_STACK_ARGS; ++k) {
        if (used_stack & (1u << k))
            result.min_stack = static_cast<uint8_t>(k + 1u);
    }
    if (result.min_stack > 0u)
        result.min_gpr = 8u;
    return result;
}

} // namespace botw::oracle
