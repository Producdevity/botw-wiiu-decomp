#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#include "botw/float_bits.h"
#include "botw/mem.h"
#include "botw/types.h"

struct BotwCallArgs {
    uint32_t gpr[8] = {}; // r3..r10
    double fpr[8] = {};   // f1..f8
    uint8_t num_gpr = 0;
    uint8_t num_fpr = 0;
    uint8_t num_stack = 0;
    uint32_t stack_sp = 0;
    uint32_t ret_r3 = 0;
    uint32_t ret_r4 = 0;
    double ret_f1 = 0.0;
};

using BotwThunkFn = void (*)(BotwCallArgs* io);
using BotwExternalHandler = void (*)(uint32_t target, BotwCallArgs* args, bool is_tail);

struct BotwExportEntry {
    uint32_t address;
    const char* name;
    const char* signature; // e.g. "u(p,u,f)"
    BotwThunkFn thunk;
};

extern "C" {
void botw_bind_runtime(uint8_t* guest_mem, uint32_t init_sp, BotwExternalHandler handler);
void botw_invoke_external(uint32_t target, BotwCallArgs* args, bool is_tail);
const BotwExportEntry* botw_get_exports(size_t* out_count);
}

namespace botw::abi {

inline std::vector<BotwExportEntry>& registry() {
    static std::vector<BotwExportEntry> entries;
    return entries;
}

template <typename T> constexpr const char* type_tag() {
    if constexpr (std::is_lvalue_reference_v<T>) {
        return "p";
    } else {
        using D = std::decay_t<T>;
        if constexpr (std::is_void_v<D>)
            return "v";
        else if constexpr (std::is_same_v<D, bool>)
            return "b";
        else if constexpr (std::is_pointer_v<D>)
            return "p";
        else if constexpr (std::is_floating_point_v<D>)
            return sizeof(D) == 4 ? "f" : "d";
        else if constexpr (std::is_signed_v<D>)
            return sizeof(D) == 8 ? "i64" : "i";
        else
            return sizeof(D) == 8 ? "u64" : "u";
    }
}

// r3..r10 hold the first eight words of integer and pointer arguments. The caller stores the rest
// on the stack, starting 8 bytes above its stack pointer.
inline constexpr int kArgRegisterWords = 8;

#if BOTW_GUEST_LAYOUT
inline be<uint32_t>& stack_arg(int word) {
    return *botw::guest_to_host<be<uint32_t>>(botw_guest_sp + 8u +
                                              4u * static_cast<uint32_t>(word - kArgRegisterWords));
}
#endif

inline void put_arg_word(BotwCallArgs& io, int& gi, uint32_t value) {
    if (gi < kArgRegisterWords) {
        io.gpr[gi] = value;
    } else {
#if BOTW_GUEST_LAYOUT
        stack_arg(gi) = value;
#endif
    }
    ++gi;
}

inline uint32_t take_arg_word(const BotwCallArgs& io, int& gi) {
    uint32_t value = 0u;
    if (gi < kArgRegisterWords) {
        value = io.gpr[gi];
    } else {
#if BOTW_GUEST_LAYOUT
        value = stack_arg(gi);
#endif
    }
    ++gi;
    return value;
}

// Counts argument words like pack_arg: `gi` words are taken, 64-bit values start at an even word.
template <typename T> constexpr int count_arg_words(int gi) {
    using Raw = std::remove_reference_t<T>;
    using D = std::decay_t<T>;
    constexpr bool is_address =
        std::is_pointer_v<D> || std::is_null_pointer_v<D> ||
        (std::is_lvalue_reference_v<T> && !std::is_arithmetic_v<Raw> && !std::is_enum_v<Raw>);
    if constexpr (is_address)
        return gi + 1;
    else if constexpr (std::is_floating_point_v<D>)
        return gi;
    else if constexpr (sizeof(D) == 8)
        return ((gi + 1) & ~1) + 2;
    else
        return gi + 1;
}

// Room on the stack for the argument words of a call that do not fit into the registers.
#if BOTW_GUEST_LAYOUT
class StackArgFrame {
    uint32_t saved_sp_ = botw_guest_sp;

  public:
    explicit StackArgFrame(int words) {
        if (words > kArgRegisterWords) {
            const uint32_t stack_words = static_cast<uint32_t>(words - kArgRegisterWords);
            botw_guest_sp -= (8u + 4u * stack_words + 15u) & ~15u;
        }
    }
    ~StackArgFrame() { botw_guest_sp = saved_sp_; }

    StackArgFrame(const StackArgFrame&) = delete;
    StackArgFrame& operator=(const StackArgFrame&) = delete;
};
#else
struct StackArgFrame {
    explicit StackArgFrame(int) {}
};
#endif

template <typename T> inline void pack_arg(BotwCallArgs& io, int& gi, int& fi, T&& val) {
    using Raw = std::remove_reference_t<T>;
    if constexpr (std::is_lvalue_reference_v<T> && !std::is_arithmetic_v<Raw> &&
                  !std::is_enum_v<Raw> && !std::is_pointer_v<Raw>) {
#if BOTW_GUEST_LAYOUT
        put_arg_word(io, gi, botw::host_to_guest(&val));
#else
        put_arg_word(io, gi, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&val)));
#endif
    } else {
        using D = std::decay_t<T>;
        if constexpr (std::is_floating_point_v<D>) {
            if (fi < 8)
                io.fpr[fi++] = botw::to_fpr(static_cast<D>(val));
        } else if constexpr (std::is_null_pointer_v<D>) {
            put_arg_word(io, gi, 0u);
        } else if constexpr (std::is_pointer_v<D>) {
#if BOTW_GUEST_LAYOUT
            put_arg_word(io, gi, botw::host_to_guest(val));
#else
            put_arg_word(io, gi, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(val)));
#endif
        } else if constexpr (sizeof(D) == 8) {
            if (gi & 1)
                ++gi;
            uint64_t u = static_cast<uint64_t>(val);
            put_arg_word(io, gi, static_cast<uint32_t>(u >> 32));
            put_arg_word(io, gi, static_cast<uint32_t>(u & 0xFFFFFFFFu));
        } else {
            put_arg_word(io, gi, static_cast<uint32_t>(val));
        }
    }
}

template <typename T> inline T unpack_arg(const BotwCallArgs& io, int& gi, int& fi) {
    if constexpr (std::is_lvalue_reference_v<T>) {
        using Pointee = std::remove_reference_t<T>;
        uint32_t raw = take_arg_word(io, gi);
#if BOTW_GUEST_LAYOUT
        return *botw::guest_to_host<Pointee>(raw);
#else
        return *reinterpret_cast<Pointee*>(static_cast<uintptr_t>(raw));
#endif
    } else {
        using D = std::decay_t<T>;
        if constexpr (std::is_floating_point_v<D>) {
            double v = (fi < 8) ? io.fpr[fi++] : 0.0;
            return botw::from_fpr<D>(v);
        } else if constexpr (std::is_pointer_v<D>) {
            uint32_t raw = take_arg_word(io, gi);
#if BOTW_GUEST_LAYOUT
            return botw::guest_to_host<std::remove_pointer_t<D>>(raw);
#else
            return reinterpret_cast<D>(static_cast<uintptr_t>(raw));
#endif
        } else if constexpr (std::is_same_v<D, bool>) {
            uint32_t raw = take_arg_word(io, gi);
            return (raw & 0xFFu) != 0;
        } else if constexpr (sizeof(D) == 8) {
            if (gi & 1)
                ++gi;
            uint32_t hi = take_arg_word(io, gi);
            uint32_t lo = take_arg_word(io, gi);
            return static_cast<D>((uint64_t(hi) << 32) | lo);
        } else {
            uint32_t raw = take_arg_word(io, gi);
            return static_cast<D>(raw);
        }
    }
}

template <typename R> inline void store_ret(BotwCallArgs& io, R&& val) {
    if constexpr (std::is_lvalue_reference_v<R>) {
#if BOTW_GUEST_LAYOUT
        io.ret_r3 = botw::host_to_guest(&val);
#else
        io.ret_r3 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&val));
#endif
    } else {
        using D = std::decay_t<R>;
        if constexpr (std::is_floating_point_v<D>) {
            io.ret_f1 = botw::to_fpr(static_cast<D>(val));
        } else if constexpr (std::is_pointer_v<D>) {
#if BOTW_GUEST_LAYOUT
            io.ret_r3 = botw::host_to_guest(val);
#else
            io.ret_r3 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(val));
#endif
        } else if constexpr (std::is_same_v<D, bool>) {
            io.ret_r3 = val ? 1u : 0u;
        } else if constexpr (sizeof(D) == 8) {
            uint64_t u = static_cast<uint64_t>(val);
            io.ret_r3 = static_cast<uint32_t>(u >> 32);
            io.ret_r4 = static_cast<uint32_t>(u & 0xFFFFFFFFu);
        } else {
            io.ret_r3 = static_cast<uint32_t>(val);
        }
    }
}

template <typename R> inline R load_ret(const BotwCallArgs& io) {
    if constexpr (std::is_void_v<R>) {
        return;
    } else if constexpr (std::is_lvalue_reference_v<R>) {
        using Pointee = std::remove_reference_t<R>;
#if BOTW_GUEST_LAYOUT
        return *botw::guest_to_host<Pointee>(io.ret_r3);
#else
        return *reinterpret_cast<Pointee*>(static_cast<uintptr_t>(io.ret_r3));
#endif
    } else {
        using D = std::decay_t<R>;
        if constexpr (std::is_floating_point_v<D>) {
            return botw::from_fpr<D>(io.ret_f1);
        } else if constexpr (std::is_pointer_v<D>) {
#if BOTW_GUEST_LAYOUT
            return botw::guest_to_host<std::remove_pointer_t<D>>(io.ret_r3);
#else
            return reinterpret_cast<D>(static_cast<uintptr_t>(io.ret_r3));
#endif
        } else if constexpr (std::is_same_v<D, bool>) {
            return io.ret_r3 != 0;
        } else if constexpr (sizeof(D) == 8) {
            return static_cast<D>((uint64_t(io.ret_r3) << 32) | io.ret_r4);
        } else {
            return static_cast<D>(io.ret_r3);
        }
    }
}

template <typename R, typename... Args> inline R call(uint32_t target, Args&&... args) {
    BotwCallArgs io{};
    int words = 0;
    ((words = count_arg_words<Args>(words)), ...);
    const StackArgFrame frame(words);
    int gi = 0, fi = 0;
    (pack_arg(io, gi, fi, std::forward<Args>(args)), ...);
    io.num_gpr = static_cast<uint8_t>(gi < kArgRegisterWords ? gi : kArgRegisterWords);
    io.num_fpr = static_cast<uint8_t>(fi);
    io.num_stack = static_cast<uint8_t>(gi > kArgRegisterWords ? (gi - kArgRegisterWords) : 0);
#if BOTW_GUEST_LAYOUT
    io.stack_sp = botw_guest_sp;
#endif
    botw_invoke_external(target, &io, false);
    return load_ret<R>(io);
}

template <typename R, typename... Args> inline R tail_call(uint32_t target, Args&&... args) {
    BotwCallArgs io{};
    int words = 0;
    ((words = count_arg_words<Args>(words)), ...);
    const StackArgFrame frame(words);
    int gi = 0, fi = 0;
    (pack_arg(io, gi, fi, std::forward<Args>(args)), ...);
    io.num_gpr = static_cast<uint8_t>(gi < kArgRegisterWords ? gi : kArgRegisterWords);
    io.num_fpr = static_cast<uint8_t>(fi);
    io.num_stack = static_cast<uint8_t>(gi > kArgRegisterWords ? (gi - kArgRegisterWords) : 0);
#if BOTW_GUEST_LAYOUT
    io.stack_sp = botw_guest_sp;
#endif
    botw_invoke_external(target, &io, true);
    return load_ret<R>(io);
}

// Pseudo address of a function that returns the lower half of the time base register (mftb).
// Hosts have to handle it in their external call handler.
inline constexpr uint32_t kReadTimeBaseTarget = 0xFFFFFF00u;

inline uint32_t read_time_base() {
#if BOTW_GUEST_LAYOUT
    return call<uint32_t>(kReadTimeBaseTarget);
#else
    return 0; // Only used for profiling.
#endif
}

// Dispatch a Wii U GHS virtual call through a GHS vtable (8-byte header + {s16 delta, s16 pad, u32
// fn}).
template <typename R, typename Obj, typename... Args>
inline R vcall(Obj* obj, uint32_t vtbl_guest_addr, uint32_t slot, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    uint32_t entry_addr = vtbl_guest_addr + 8u + slot * 8u;
    uint16_t raw_delta{};
    uint32_t raw_fn{};
    std::memcpy(&raw_delta, botw_guest_mem + entry_addr, 2);
    std::memcpy(&raw_fn, botw_guest_mem + entry_addr + 4u, 4);
    int16_t delta = static_cast<int16_t>(__builtin_bswap16(raw_delta));
    uint32_t fn_addr = __builtin_bswap32(raw_fn);
    uint32_t adj_this = botw::host_to_guest(obj) + static_cast<uint32_t>(int32_t(delta));
    return call<R>(fn_addr, botw::guest_to_host<void>(adj_this), std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vtbl_guest_addr;
    (void)slot;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>)
        return R{};
#endif
}

template <typename R, typename... Args> inline std::string build_sig() {
    std::string s = type_tag<R>();
    s += '(';
    bool first = true;
    auto add = [&](const char* t) {
        if (!first)
            s += ',';
        first = false;
        s += t;
    };
    (add(type_tag<Args>()), ...);
    s += ')';
    return s;
}

template <auto Fn> struct Exporter;

template <typename R, typename... Args, R (*Fn)(Args...)> struct Exporter<Fn> {
    static void thunk(BotwCallArgs* io) {
        int gi = 0, fi = 0;
        std::tuple<Args...> unpacked{unpack_arg<Args>(*io, gi, fi)...};
        if constexpr (std::is_void_v<R>) {
            std::apply(Fn, unpacked);
        } else {
            store_ret<R>(*io, std::apply(Fn, unpacked));
        }
    }
    static const char* sig() {
        static std::string s = build_sig<R, Args...>();
        return s.c_str();
    }
};

template <typename C, typename R, typename... Args, R (C::*Fn)(Args...)> struct Exporter<Fn> {
    static void thunk(BotwCallArgs* io) {
        int gi = 0, fi = 0;
        C* self = unpack_arg<C*>(*io, gi, fi);
        std::tuple<Args...> unpacked{unpack_arg<Args>(*io, gi, fi)...};
        auto invoke = [&](Args... a) -> R { return (self->*Fn)(std::forward<Args>(a)...); };
        if constexpr (std::is_void_v<R>) {
            std::apply(invoke, unpacked);
        } else {
            store_ret<R>(*io, std::apply(invoke, unpacked));
        }
    }
    static const char* sig() {
        static std::string s = build_sig<R, C*, Args...>();
        return s.c_str();
    }
};

template <typename C, typename R, typename... Args, R (C::*Fn)(Args...) const> struct Exporter<Fn> {
    static void thunk(BotwCallArgs* io) {
        int gi = 0, fi = 0;
        const C* self = unpack_arg<const C*>(*io, gi, fi);
        std::tuple<Args...> unpacked{unpack_arg<Args>(*io, gi, fi)...};
        auto invoke = [&](Args... a) -> R { return (self->*Fn)(std::forward<Args>(a)...); };
        if constexpr (std::is_void_v<R>) {
            std::apply(invoke, unpacked);
        } else {
            store_ret<R>(*io, std::apply(invoke, unpacked));
        }
    }
    static const char* sig() {
        static std::string s = build_sig<R, const C*, Args...>();
        return s.c_str();
    }
};

struct Registrar {
    Registrar(uint32_t addr, const char* name, const char* sig, BotwThunkFn fn) {
        registry().push_back({addr, name, sig, fn});
    }
};

} // namespace botw::abi

#define BOTW_CAT_IMPL(a, b) a##b
#define BOTW_CAT(a, b) BOTW_CAT_IMPL(a, b)

#if BOTW_GUEST_LAYOUT
#define BOTW_EXPORT(Address, ...)                                                                  \
    static const ::botw::abi::Registrar BOTW_CAT(_botw_export_reg_, __LINE__)(                     \
        static_cast<uint32_t>(Address), #__VA_ARGS__, ::botw::abi::Exporter<__VA_ARGS__>::sig(),   \
        &::botw::abi::Exporter<__VA_ARGS__>::thunk)

#define BOTW_EXPORT_OVERLOAD(Address, Sig, ...)                                                    \
    static const ::botw::abi::Registrar BOTW_CAT(_botw_export_reg_, __LINE__)(                     \
        static_cast<uint32_t>(Address), #__VA_ARGS__,                                              \
        ::botw::abi::Exporter<static_cast<Sig>(__VA_ARGS__)>::sig(),                               \
        &::botw::abi::Exporter<static_cast<Sig>(__VA_ARGS__)>::thunk)
#else
#define BOTW_EXPORT(Address, ...)
#define BOTW_EXPORT_OVERLOAD(Address, Sig, ...)
#endif
