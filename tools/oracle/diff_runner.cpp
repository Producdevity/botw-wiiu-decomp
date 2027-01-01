#include <dlfcn.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <span>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "allocation_input.h"
#include "botw/abi.h"
#include "fuzz_hints.h"
#include "guest_arena.h"
#include "ppc_vm.h"
#include "rpx_loader.h"
#include "trace_format.h"

namespace {

using namespace botw::oracle;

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

struct ArgCounts {
    uint8_t gpr = 0;
    uint8_t fpr = 0;
    uint8_t stack = 0;
};

ArgCounts sig_arg_counts(const ParsedSig& sig) {
    uint32_t words = 0;
    uint8_t fi = 0;
    for (const auto& t : sig.params) {
        if (t == "f" || t == "d") {
            if (fi < 8)
                ++fi;
        } else if (t == "i64" || t == "u64") {
            if (words & 1u)
                ++words;
            words += 2u;
        } else {
            ++words;
        }
    }
    ArgCounts out;
    out.gpr = static_cast<uint8_t>(words < 8u ? words : 8u);
    out.fpr = fi;
    if (words > 8u) {
        uint32_t s = words - 8u;
        out.stack =
            static_cast<uint8_t>(s < CallEvent::MAX_STACK_ARGS ? s : CallEvent::MAX_STACK_ARGS);
    }
    return out;
}

std::unordered_map<uint32_t, uint32_t> load_function_sizes(const std::string& tsv_path) {
    std::unordered_map<uint32_t, uint32_t> sizes;
    sizes.reserve(210000);
    std::ifstream in(tsv_path, std::ios::binary);
    std::string line;
    std::getline(in, line); // header
    while (std::getline(in, line)) {
        if (line.empty())
            continue;
        const char* p = line.c_str();
        char* end1 = nullptr;
        uint32_t addr = static_cast<uint32_t>(std::strtoul(p, &end1, 16));
        if (!end1 || *end1 != '\t')
            continue;
        char* end2 = nullptr;
        uint32_t sz = static_cast<uint32_t>(std::strtoul(end1 + 1, &end2, 10));
        if (end2 > end1 + 1)
            sizes.emplace(addr, sz);
    }
    return sizes;
}

struct CandCallEvent {
    uint32_t target = 0;
    uint32_t gpr[8] = {};
    double fpr[8] = {};
    std::string str_arg[8];
    uint32_t stack_args[CallEvent::MAX_STACK_ARGS] = {};
    std::string stack_str_arg[CallEvent::MAX_STACK_ARGS];
    uint8_t num_gpr = 0;
    uint8_t num_fpr = 0;
    uint8_t num_stack = 0;
    uint8_t num_stack_captured = 0;
    bool is_tail = false;
    std::optional<uint32_t> allocation_size;
};

struct MockContext {
    uint64_t iter_seed = 0;
    uint32_t iter = 0;
    uint32_t seq = 0;
    uint32_t current_entry = 0;
    uint32_t depth = 0;
    GuestArena* arena = nullptr;
    const std::unordered_map<uint32_t, BotwThunkFn>* follow_thunks = nullptr;
    const std::vector<uint32_t>* const_hints = nullptr;
    const std::vector<uint32_t>* str_hints = nullptr;
    const std::vector<uint32_t>* switch_hints = nullptr;
    const TraceCase* trace_case = nullptr;
    std::span<const CallEvent> reference_calls;
    std::vector<CandCallEvent> cand_calls;
};

thread_local MockContext* g_mock = nullptr;

void capture_cand_arg_string(const GuestArena& arena, uint32_t ptr, std::string& out) {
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
    } else if ((ptr >= 0x10000000u && ptr < 0x10800000u) ||
               (ptr >= GuestArena::STRPOOL_BASE && ptr < GuestArena::STACK_BASE)) {
        if (read_bounded_cstr(arena, ptr, out)) {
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
    if (g_mock->follow_thunks && target != g_mock->current_entry && g_mock->depth < 15) {
        auto it = g_mock->follow_thunks->find(target);
        if (it != g_mock->follow_thunks->end()) {
            ++g_mock->depth;
            it->second(args);
            --g_mock->depth;
            return;
        }
    }
    const auto calls = g_mock->reference_calls;
    const auto size_index =
        g_mock->seq < calls.size() ? calls[g_mock->seq].allocation_size_index : 0;
    CandCallEvent ev;
    ev.target = target;
    ev.is_tail = is_tail;
    ev.num_gpr = args->num_gpr;
    ev.num_fpr = args->num_fpr;
    ev.num_stack = args->num_stack;
    for (int i = 0; i < 8; ++i) {
        ev.gpr[i] = args->gpr[i];
        ev.fpr[i] = args->fpr[i];
        if (g_mock->arena && i < ev.num_gpr) {
            if (size_index && i == size_index)
                ev.allocation_size = read_stack_size(*g_mock->arena, ev.gpr[i]);
            else
                capture_cand_arg_string(*g_mock->arena, ev.gpr[i], ev.str_arg[i]);
        }
    }
    constexpr uint32_t kStackEnd = GuestArena::STACK_BASE + GuestArena::STACK_SIZE;
    const uint32_t nstack = std::min<uint32_t>(ev.num_stack, CallEvent::MAX_STACK_ARGS);
    for (uint32_t k = 0; k < nstack; ++k) {
        uint32_t addr = args->stack_sp + 8u + 4u * k;
        if (g_mock->arena && args->stack_sp != 0u && addr >= GuestArena::STACK_BASE &&
            addr + 4u <= kStackEnd && g_mock->arena->is_mapped(addr) &&
            g_mock->arena->is_mapped(addr + 3u)) {
            ev.stack_args[k] = g_mock->arena->r32(addr);
            capture_cand_arg_string(*g_mock->arena, ev.stack_args[k], ev.stack_str_arg[k]);
            ev.num_stack_captured = static_cast<uint8_t>(k + 1u);
        } else {
            break;
        }
    }
    g_mock->cand_calls.push_back(std::move(ev));
    uint32_t call_idx = g_mock->seq++;
    if (g_mock->trace_case && call_idx < g_mock->trace_case->calls.size()) {
        const auto& cm = g_mock->trace_case->calls[call_idx];
        if (cm.target == 0 || cm.target == target) {
            if (g_mock->arena)
                apply_trace_out_writes(*g_mock->arena, cm, args->gpr);
            args->ret_r3 = cm.ret_r3;
            args->ret_r4 = cm.ret_r4;
            args->ret_f1 = cm.ret_f1;
            return;
        }
    }
    compute_mock_return(g_mock->iter_seed, g_mock->iter, call_idx, target, g_mock->const_hints,
                        g_mock->str_hints, args->ret_r3, args->ret_r4, args->ret_f1,
                        g_mock->switch_hints);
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

// How far integer arguments are reduced. Counts and sizes are usually random 32-bit values, and a
// loop over that many elements does not finish within the step limit.
enum class IntRange {
    Full,
    Small, // -1 is kept because it is often a special value.
    Tiny,
};

uint32_t reduce_int(uint32_t value, IntRange range) {
    constexpr uint32_t MAX_SMALL = 255u;
    if (range == IntRange::Full || value <= 15u)
        return value;
    if (range == IntRange::Small && (value <= MAX_SMALL || value == 0xFFFFFFFFu))
        return value;
    return value & 15u;
}

void build_inputs(const ParsedSig& sig, uint32_t iter, SplitMix64& rng, BotwCallArgs& io,
                  uint32_t heap_seed_bytes, const std::vector<uint32_t>& const_hints,
                  const std::vector<uint32_t>& str_hints, const std::vector<uint32_t>& switch_hints,
                  uint8_t* stack_seed = nullptr, uint32_t stack_seed_bytes = 0,
                  IntRange int_range = IntRange::Full) {
    (void)heap_seed_bytes;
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
    auto put_word = [&](uint32_t val) {
        if (gi < 8) {
            io.gpr[gi] = val;
        } else if (stack_seed) {
            uint32_t off = 8u + 4u * static_cast<uint32_t>(gi - 8);
            if (off + 4u <= stack_seed_bytes) {
                uint32_t be = __builtin_bswap32(val);
                std::memcpy(stack_seed + off, &be, 4);
            }
        }
        ++gi;
    };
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
            } else if (idx > 0 && !str_hints.empty() &&
                       ((iter % 23 == 0) || (str_hints.size() > 32u && (iter % 7 == 0))) &&
                       (rng.u32() & 3u) == 0u) {
                size_t step = (str_hints.size() > 32u) ? (iter / 7u + iter / 23u) : (iter / 23u);
                ptr = str_hints[(step + idx) % str_hints.size()];
            } else {
                // Distinct non-overlapping regions inside the first 16 KiB of seeded heap
                // so large structs (up to 48+ KiB) have valid backing above every pointer param.
                uint32_t slot = static_cast<uint32_t>((idx * 256u) % (16384u - 256u));
                uint32_t jitter = (iter < 8) ? 0u : ((rng.u32() & 7u) * 16u);
                ptr = GuestArena::HEAP_BASE + slot + jitter;
            }
            put_word(ptr);
        } else if (t == "b") {
            put_word((iter == 0) ? 0u : (iter == 1 ? 1u : (rng.u32() & 1u)));
        } else if (t == "i64" || t == "u64") {
            if (gi & 1)
                ++gi;
            const uint32_t high = (iter < 18) ? EDGE_INTS[iter] : rng.u32();
            const uint32_t low = rng.u32();
            put_word((int_range == IntRange::Full) ? high : 0u);
            put_word(reduce_int(low, int_range));
        } else {
            uint32_t v;
            if (iter < 18) {
                v = EDGE_INTS[(iter + idx) % 18];
            } else if (!switch_hints.empty() && ((iter & 7u) == 3u || (iter & 7u) == 7u)) {
                v = switch_hints[((iter >> 2) + idx) % switch_hints.size()];
            } else if (!const_hints.empty() &&
                       ((iter % 7) == 0 || (iter % 29) == 0 || (iter % 31) == 0)) {
                v = const_hints[(iter + rng.u32()) % const_hints.size()];
            } else if ((iter % 6) == 0) {
                v = rng.u32() & 7u;
            } else if ((iter & 3u) == 0) {
                v = EDGE_INTS[(iter + idx + (rng.u32() & 15u)) % 18];
            } else {
                v = rng.u32();
            }
            put_word(reduce_int(v, int_range));
        }
    }
    io.num_gpr = static_cast<uint8_t>(gi < 8 ? gi : 8);
    io.num_fpr = static_cast<uint8_t>(fi);
    io.num_stack = static_cast<uint8_t>(
        gi > 8 ? std::min<int>(gi - 8, static_cast<int>(CallEvent::MAX_STACK_ARGS)) : 0);
}

bool is_stack_local_ptr(uint32_t addr) {
    return addr >= GuestArena::STACK_BASE && addr < GuestArena::STACK_INIT_SP;
}

} // namespace

int main(int argc, char** argv) {
    std::string rpx_path;
    std::string expected_sha;
    std::string lib_path;
    std::string func_table_path;
    uint32_t filter_addr = 0;
    std::string addrs_file_path;
    std::string trace_path;
    uint32_t shard_idx = 0;
    uint32_t shard_count = 1;
    uint32_t override_size = 0;
    uint32_t iters = 2000;
    uint64_t seed = 0xB070208ull;
    uint32_t allow_ulp = 0;
    enum class FollowMode { All, Target, None };
    FollowMode follow_mode = FollowMode::All;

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
        else if (arg == "--trace")
            trace_path = next_val();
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
        else if (arg == "--follow") {
            std::string fm = next_val();
            if (fm == "all")
                follow_mode = FollowMode::All;
            else if (fm == "target")
                follow_mode = FollowMode::Target;
            else if (fm == "none")
                follow_mode = FollowMode::None;
            else {
                std::cerr << "invalid --follow value, expected all, target, or none\n";
                return 2;
            }
        } else {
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

    std::unordered_map<uint32_t, std::vector<TraceCase>> trace_by_entry;
    if (!trace_path.empty()) {
        if (!load_trace_file(trace_path, trace_by_entry, err)) {
            std::cerr << "{\"ok\":false,\"error\":\"" << json_escape(err) << "\"}\n";
            return 1;
        }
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
    std::unordered_map<uint32_t, ArgCounts> export_arg_counts;
    std::unordered_map<uint32_t, MinArgCounts> inferred_arg_counts;
    export_arg_counts.reserve(export_count);
    for (size_t ei = 0; ei < export_count; ++ei) {
        if (exports[ei].signature && exports[ei].signature[0] != '\0') {
            export_arg_counts.emplace(exports[ei].address,
                                      sig_arg_counts(parse_sig(exports[ei].signature)));
        }
    }
    if (follow_mode != FollowMode::None) {
        for (size_t ei = 0; ei < export_count; ++ei) {
            uint32_t ea = exports[ei].address;
            if (follow_mode == FollowMode::Target && !filter_addrs.empty() &&
                filter_addrs.find(ea) == filter_addrs.end()) {
                continue;
            }
            auto it = func_sizes.find(ea);
            if (it != func_sizes.end()) {
                follow_spans[ea] = it->second;
                follow_thunks[ea] = exports[ei].thunk;
            }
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
        const ArgCounts top_arg_counts = sig_arg_counts(sig);
        constexpr uint32_t STACK_SEED_BYTES = 8u + 4u * CallEvent::MAX_STACK_ARGS;
        uint8_t stack_seed[STACK_SEED_BYTES] = {};
        CoverageTracker cov;
        uint32_t total_insns =
            PPCVM::count_reachable_insns(arena_ppc, exp.address, exp.address + fn_size);
        std::vector<uint32_t> bss_refs =
            collect_bss_refs(arena_ppc, exp.address, exp.address + fn_size, &follow_spans, 3u);
        FunctionHints hints = collect_func_hints(arena_ppc, exp.address, exp.address + fn_size);
        std::vector<std::pair<uint32_t, uint32_t>> bss_writes;
        bss_writes.reserve(bss_refs.size());

        bool fn_ok = true;
        uint32_t passed_iters = 0;
        uint32_t completed_iters = 0;
        uint32_t both_faulted_iters = 0;
        uint32_t reduced_iters = 0;
        uint32_t small_timeouts = 0;
        uint32_t timed_out_iters = 0;
        // Once an input runs into the step limit, large integers are avoided for this function.
        IntRange default_range = IntRange::Full;
        IntRange int_range = default_range;
        std::string fail_reason;
        uint32_t fail_iter = 0;

        if (sig.ret != "f" && sig.ret != "d" &&
            PPCVM::has_liveout_f1_return(arena_ppc, exp.address, exp.address + fn_size)) {
            fn_ok = false;
            fail_reason = "return signature mismatch: PPC returns float in f1 before blr, but "
                          "candidate declared '" +
                          sig.ret + "'";
        }

        const std::vector<TraceCase>* fn_traces = nullptr;
        if (auto tit = trace_by_entry.find(exp.address); tit != trace_by_entry.end())
            fn_traces = &tit->second;
        const uint32_t num_traces = fn_traces ? static_cast<uint32_t>(fn_traces->size()) : 0u;
        const uint32_t total_iters = num_traces + iters;

        for (uint32_t it = 0; fn_ok && it < total_iters; ++it) {
            const TraceCase* active_trace = (it < num_traces) ? &(*fn_traces)[it] : nullptr;
            const uint32_t fuzz_it = active_trace ? 0u : (it - num_traces);
            uint64_t iter_seed =
                seed ^ (uint64_t(exp.address) << 20) ^ (uint64_t(fuzz_it) * 0x517cc1b727220a95ull);
            SplitMix64 rng(iter_seed);

            BotwCallArgs in_args{};
            if (active_trace) {
                std::fill(heap_seed.begin(), heap_seed.end(), 0);
                arena_ppc.begin_iteration(heap_seed.data(), HEAP_SEED_BYTES, nullptr, 0);
                arena_cand.begin_iteration(heap_seed.data(), HEAP_SEED_BYTES, nullptr, 0);
                for (const auto& mp : active_trace->mem_patches) {
                    if (!mp.bytes.empty()) {
                        arena_ppc.seed_trace_bytes(mp.addr, mp.bytes.data(),
                                                   static_cast<uint32_t>(mp.bytes.size()));
                        arena_cand.seed_trace_bytes(mp.addr, mp.bytes.data(),
                                                    static_cast<uint32_t>(mp.bytes.size()));
                    }
                }
                for (int k = 0; k < 8; ++k) {
                    in_args.gpr[k] = active_trace->gpr[k];
                    in_args.fpr[k] = active_trace->fpr[k];
                }
            } else {
                fill_heap_seed(heap_seed, rng, fuzz_it, hints.consts, hints.rodata_strs,
                               &hints.switch_vals);
                std::memset(stack_seed, 0, sizeof(stack_seed));
                build_inputs(sig, fuzz_it, rng, in_args, HEAP_SEED_BYTES, hints.consts,
                             hints.rodata_strs, hints.switch_vals,
                             top_arg_counts.stack > 0 ? stack_seed : nullptr,
                             top_arg_counts.stack > 0 ? STACK_SEED_BYTES : 0u, int_range);

                arena_ppc.begin_iteration(heap_seed.data(), HEAP_SEED_BYTES,
                                          top_arg_counts.stack > 0 ? stack_seed : nullptr,
                                          top_arg_counts.stack > 0 ? STACK_SEED_BYTES : 0u);
                arena_cand.begin_iteration(heap_seed.data(), HEAP_SEED_BYTES,
                                           top_arg_counts.stack > 0 ? stack_seed : nullptr,
                                           top_arg_counts.stack > 0 ? STACK_SEED_BYTES : 0u);

                if (!bss_refs.empty() && fuzz_it >= 2u && (fuzz_it % 4u) != 0u) {
                    bss_writes.clear();
                    for (uint32_t baddr : bss_refs) {
                        uint32_t r = rng.u32();
                        uint32_t val = 0u;
                        if ((fuzz_it % 4u) == 1u || (fuzz_it % 4u) == 2u) {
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
            CoverageTracker run_cov;
            // Inputs that do not finish are expensive, so fewer steps are spent once they are
            // common.
            constexpr uint64_t MAX_STEPS = 600000;
            constexpr uint64_t MAX_STEPS_AFTER_TIMEOUTS = 20000;
            constexpr uint32_t COMMON_TIMEOUTS = 4;
            const uint64_t max_steps = !active_trace && timed_out_iters >= COMMON_TIMEOUTS
                                           ? MAX_STEPS_AFTER_TIMEOUTS
                                           : MAX_STEPS;
            VMResult ppc_res = vm.run(
                arena_ppc, ppc_st, exp.address, exp.address + fn_size,
                [&](uint32_t target, bool /*is_tail*/, PPCState& st) {
                    uint32_t call_idx = ppc_call_seq++;
                    if (active_trace && call_idx < active_trace->calls.size()) {
                        const auto& cm = active_trace->calls[call_idx];
                        if (cm.target == 0 || cm.target == target) {
                            uint32_t call_gpr[8];
                            for (int k = 0; k < 8; ++k)
                                call_gpr[k] = st.r[3 + k];
                            apply_trace_out_writes(arena_ppc, cm, call_gpr);
                            st.r[3] = cm.ret_r3;
                            st.r[4] = cm.ret_r4;
                            st.f[1] = cm.ret_f1;
                            st.ps1[1] = cm.ret_f1;
                            return;
                        }
                    }
                    uint32_t r3 = 0, r4 = 0;
                    double f1 = 0.0;
                    compute_mock_return(iter_seed, fuzz_it, call_idx, target, &hints.consts,
                                        &hints.rodata_strs, r3, r4, f1, &hints.switch_vals);
                    st.r[3] = r3;
                    st.r[4] = r4;
                    st.f[1] = f1;
                    st.ps1[1] = f1;
                },
                &run_cov, max_steps, &follow_spans);

            if (ppc_res.timed_out && !active_trace && int_range != IntRange::Tiny) {
                // A few attempts with -1 are enough if they do not finish either.
                constexpr uint32_t MAX_SMALL_TIMEOUTS = 4;
                if (int_range == IntRange::Full)
                    default_range = IntRange::Small;
                else if (++small_timeouts >= MAX_SMALL_TIMEOUTS)
                    default_range = IntRange::Tiny;
                int_range = int_range == IntRange::Full ? IntRange::Small : IntRange::Tiny;
                --it; // Repeat the iteration with the same seed.
                continue;
            }
            if (ppc_res.timed_out && !active_trace) {
                // Counts in memory can be large, too. There is no result to compare with.
                ++timed_out_iters;
                int_range = default_range;
                continue;
            }
            // Code that was only reached by an abandoned attempt has not been compared.
            cov.executed_pcs.merge(run_cov.executed_pcs);
            cov.edges.merge(run_cov.edges);
            if (int_range != IntRange::Full)
                ++reduced_iters;
            int_range = default_range;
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
            mctx.reference_calls = ppc_res.calls;
            mctx.iter_seed = iter_seed;
            mctx.iter = fuzz_it;
            mctx.current_entry = exp.address;
            mctx.arena = &arena_cand;
            mctx.follow_thunks = &follow_thunks;
            mctx.const_hints = &hints.consts;
            mctx.str_hints = &hints.rodata_strs;
            mctx.switch_hints = &hints.switch_vals;
            mctx.trace_case = active_trace;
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
                ++both_faulted_iters;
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
                if (auto ait = export_arg_counts.find(cb.target); ait != export_arg_counts.end()) {
                    const uint8_t exp_gpr = ait->second.gpr;
                    const uint8_t exp_fpr = ait->second.fpr;
                    const uint8_t exp_stack = ait->second.stack;
                    if (cb.num_gpr < exp_gpr || cb.num_fpr < exp_fpr || cb.num_stack < exp_stack) {
                        fn_ok = false;
                        fail_iter = it;
                        std::ostringstream oss;
                        oss << "call[" << ci << "] dropped arguments for 0x" << std::hex
                            << cb.target << std::dec << ": expected gpr=" << int(exp_gpr)
                            << " fpr=" << int(exp_fpr) << " stack=" << int(exp_stack)
                            << " got gpr=" << int(cb.num_gpr) << " fpr=" << int(cb.num_fpr)
                            << " stack=" << int(cb.num_stack);
                        fail_reason = oss.str();
                        break;
                    }
                } else if (auto sit = func_sizes.find(cb.target); sit != func_sizes.end()) {
                    auto iit = inferred_arg_counts.find(cb.target);
                    if (iit == inferred_arg_counts.end()) {
                        MinArgCounts inferred = PPCVM::infer_min_arg_counts(
                            arena_ppc, cb.target, cb.target + sit->second);
                        iit = inferred_arg_counts.emplace(cb.target, inferred).first;
                    }
                    const MinArgCounts& req = iit->second;
                    if (cb.num_gpr < req.min_gpr || cb.num_fpr < req.min_fpr ||
                        cb.num_stack < req.min_stack) {
                        fn_ok = false;
                        fail_iter = it;
                        std::ostringstream oss;
                        oss << "call[" << ci << "] missing arguments for un-exported 0x" << std::hex
                            << cb.target << std::dec << ": inferred min gpr=" << int(req.min_gpr)
                            << " fpr=" << int(req.min_fpr) << " stack=" << int(req.min_stack)
                            << " got gpr=" << int(cb.num_gpr) << " fpr=" << int(cb.num_fpr)
                            << " stack=" << int(cb.num_stack);
                        fail_reason = oss.str();
                        break;
                    }
                }
                if (pa.allocation_size_index) {
                    if (cb.num_gpr != pa.allocation_size_index + 1 || cb.num_fpr || cb.num_stack ||
                        !std::equal(pa.gpr, pa.gpr + pa.allocation_size_index, cb.gpr) ||
                        !pa.allocation_size || pa.allocation_size != cb.allocation_size) {
                        fn_ok = false;
                        fail_iter = it;
                        fail_reason = "call[" + std::to_string(ci) + "] allocation input mismatch";
                        break;
                    }
                    continue;
                }
                auto arg_words_match = [](uint32_t ppc_val, const std::string& ppc_str,
                                          uint32_t cand_val, const std::string& cand_str) -> bool {
                    if (ppc_val == cand_val) {
                        if (is_stack_local_ptr(ppc_val) &&
                            (!ppc_str.empty() || !cand_str.empty())) {
                            return ppc_str == cand_str;
                        }
                        return true;
                    }
                    // Match captured SafeString or C-string literals by content rather than
                    // raw stack/.rodata address so C++ code can use real string literals.
                    if (!ppc_str.empty() && ppc_str == cand_str) {
                        return true;
                    }
                    if (is_stack_local_ptr(ppc_val) && is_stack_local_ptr(cand_val) &&
                        ppc_str.empty() && cand_str.empty()) {
                        return true;
                    }
                    return false;
                };
                for (uint8_t gi = 0; gi < cb.num_gpr && gi < 8; ++gi) {
                    if (!arg_words_match(pa.gpr[gi], pa.str_arg[gi], cb.gpr[gi], cb.str_arg[gi])) {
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
                for (uint8_t si = 0; si < cb.num_stack && si < CallEvent::MAX_STACK_ARGS; ++si) {
                    if (si >= pa.num_stack_captured || si >= cb.num_stack_captured) {
                        fn_ok = false;
                        fail_iter = it;
                        std::ostringstream oss;
                        oss << "call[" << ci << "] stack[" << int(si)
                            << "] unmapped (ppc_cap=" << int(pa.num_stack_captured)
                            << " cand_cap=" << int(cb.num_stack_captured) << ")";
                        fail_reason = oss.str();
                        break;
                    }
                    if (!arg_words_match(pa.stack_args[si], pa.stack_str_arg[si], cb.stack_args[si],
                                         cb.stack_str_arg[si])) {
                        fn_ok = false;
                        fail_iter = it;
                        std::ostringstream oss;
                        oss << "call[" << ci << "] stack[" << int(si) << "] mismatch: ppc=0x"
                            << std::hex << pa.stack_args[si];
                        if (!pa.stack_str_arg[si].empty())
                            oss << " (" << pa.stack_str_arg[si] << ")";
                        oss << " cand=0x" << cb.stack_args[si];
                        if (!cb.stack_str_arg[si].empty())
                            oss << " (" << cb.stack_str_arg[si] << ")";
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
                        if (read_bounded_cstr(arena_ppc, wp, sp) &&
                            read_bounded_cstr(arena_cand, wc, sc) && sp == sc) {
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
            ++completed_iters;
            ++passed_iters;
        }

        if (top_arg_counts.stack > 0) {
            static constexpr uint8_t zero_stack[STACK_SEED_BYTES] = {};
            arena_ppc.begin_iteration(nullptr, 0, zero_stack, STACK_SEED_BYTES);
            arena_cand.begin_iteration(nullptr, 0, zero_stack, STACK_SEED_BYTES);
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
                  << ",\"iters_passed\":" << passed_iters
                  << ",\"iters_completed\":" << completed_iters
                  << ",\"iters_both_faulted\":" << both_faulted_iters
                  << ",\"iters_reduced\":" << reduced_iters
                  << ",\"iters_timed_out\":" << timed_out_iters
                  << ",\"iters_total\":" << total_iters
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
