#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "botw/abi.h"
#include "guest_arena.h"

namespace botw::oracle {

struct PPCState {
    uint32_t r[32] = {};
    double f[32] = {};
    double ps1[32] = {};
    uint32_t cr = 0;
    uint32_t lr = 0;
    uint32_t ctr = 0;
    uint32_t xer = 0;
    uint32_t fpscr = 0;
    uint32_t gqr[8] = {};
    uint32_t res_addr = 0;
    uint32_t res_val = 0;
    bool has_res = false;
    uint32_t pc = 0;
};

struct CallEvent {
    static constexpr uint32_t MAX_STACK_ARGS = 16;
    uint32_t target = 0;
    uint32_t gpr[8] = {}; // r3..r10
    double fpr[8] = {};   // f1..f8
    std::string str_arg[8];
    uint32_t stack_args[MAX_STACK_ARGS] = {}; // [r1+8], [r1+12], ...
    std::string stack_str_arg[MAX_STACK_ARGS];
    uint8_t num_stack_captured = 0;
    uint8_t allocation_size_index = 0;
    std::optional<uint32_t> allocation_size;
    bool is_tail = false;
};

struct MinArgCounts {
    uint8_t min_gpr = 0;
    uint8_t min_fpr = 0;
    uint8_t min_stack = 0;
};

struct VMResult {
    bool ok = false;
    bool faulted = false;
    bool timed_out = false;
    bool unsupported_insn = false;
    uint32_t fault_addr = 0;
    uint32_t bad_pc = 0;
    uint32_t bad_word = 0;
    uint64_t steps = 0;
    std::string error;
    std::vector<CallEvent> calls;
};

struct CoverageTracker {
    std::unordered_set<uint32_t> executed_pcs;
    std::unordered_set<uint64_t> edges; // (from_pc << 32) | to_pc
};

// Interceptor called when PPC VM executes an external bl / bctrl / tail-b.
// Should populate mock return values in st.r[3], st.r[4], st.f[1], st.ps1[1].
using CallInterceptor = std::function<void(uint32_t target, bool is_tail, PPCState& st)>;

class PPCVM {
  public:
    static constexpr uint32_t RETURN_SENTINEL = 0xFFFFFFFCu;
    // Reads of the time base are reported as calls of this address. See botw::abi::read_time_base.
    static constexpr uint32_t READ_TIME_BASE_TARGET = botw::abi::kReadTimeBaseTarget;

    VMResult run(GuestArena& arena, PPCState& st, uint32_t entry, uint32_t span_end,
                 const CallInterceptor& on_call, CoverageTracker* cov = nullptr,
                 uint64_t max_steps = 500000,
                 const std::unordered_map<uint32_t, uint32_t>* follow_spans = nullptr);

    // Count reachable instruction PCs inside [entry, span_end) for coverage denominator.
    static uint32_t count_reachable_insns(const GuestArena& arena, uint32_t entry,
                                          uint32_t span_end);

    // Detect PPC functions that produce a live-out floating-point value in f1 directly before blr.
    static bool has_liveout_f1_return(const GuestArena& arena, uint32_t entry, uint32_t span_end);

    // Conservative static lower bound on r3..r10, f1..f8, and stack args read-before-write.
    static MinArgCounts infer_min_arg_counts(const GuestArena& arena, uint32_t entry,
                                             uint32_t span_end);
};

} // namespace botw::oracle
