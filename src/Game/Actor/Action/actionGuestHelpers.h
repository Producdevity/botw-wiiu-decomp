// Dual-mode Wii U / native layout helpers for uking::action implementations.
#pragma once

#include <cmath>
#include <cstring>
#include <type_traits>
#include <utility>

#include "Game/Actor/Action/actionCommon.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "prim/seadRuntimeTypeInfo.h"

namespace uking::action::detail {

constexpr u32 kOperatorNewAddr = 0x0308e578u;
constexpr u32 kOperatorDeleteAddr = 0x0308e6d0u;

template <u32 Size> struct LocalStorage {
    u8 raw[Size];
};

/// Copies whole words, for example the 12 of a 3x4 matrix.
inline void copyWords(void* dst, const void* src, u32 count) {
    for (u32 i = 0; i < count; ++i)
        writeField<u32>(dst, static_cast<s32>(i * 4u),
                        readField<u32>(src, static_cast<s32>(i * 4u)));
}

inline void* allocObject(u32 size) { return botw::abi::call<void*>(kOperatorNewAddr, size); }

inline void freeObject(void* ptr) { botw::abi::call<void>(kOperatorDeleteAddr, ptr); }

inline void setVtable(void* base, s32 offset, u32 vtbl_addr) {
#if BOTW_GUEST_LAYOUT
    writeField<u32>(base, offset, vtbl_addr);
#else
    (void)base;
    (void)offset;
    (void)vtbl_addr;
#endif
}

inline void writeGuestPtr(void* base, s32 offset, u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    writeField<u32>(base, offset, guest_addr);
#else
    (void)base;
    (void)offset;
    (void)guest_addr;
#endif
}

inline u32 guestAddrOf(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr ? botw::host_to_guest(ptr) : 0u;
#else
    (void)ptr;
    return 0u;
#endif
}

template <typename T> inline T readGuest(u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    be<T> val{};
    std::memcpy(&val, botw::guest_to_host<const void>(guest_addr), sizeof(val));
    return static_cast<T>(val);
#else
    (void)guest_addr;
    return T{};
#endif
}

template <typename T> inline void writeGuest(u32 guest_addr, T value) {
#if BOTW_GUEST_LAYOUT
    be<T> val(value);
    std::memcpy(botw::guest_to_host<void>(guest_addr), &val, sizeof(val));
#else
    (void)guest_addr;
    (void)value;
#endif
}

inline void* addOffset(void* base, s32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<void>(botw::host_to_guest(base) + static_cast<u32>(offset));
#else
    return static_cast<u8*>(base) + offset;
#endif
}

inline const void* addOffset(const void* base, s32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<const void>(botw::host_to_guest(base) + static_cast<u32>(offset));
#else
    return static_cast<const u8*>(base) + offset;
#endif
}

template <typename R, typename... Args>
inline R vcallSlot(const void* obj, s32 vptr_offset, u32 slot, Args&&... args) {
    return vcallAt<R>(obj, vptr_offset, 0x0c + static_cast<s32>(slot * 8u),
                      std::forward<Args>(args)...);
}

template <typename R, typename ThisT, typename... Args>
inline R vcallWithThis(const void* vtbl_obj, s32 vptr_offset, s32 slot_offset, ThisT&& this_arg,
                       Args&&... args) {
#if BOTW_GUEST_LAYOUT
    u32 vtbl = readField<u32>(vtbl_obj, vptr_offset);
    be<u32> fn{};
    u32 fn_ea = vtbl + static_cast<u32>(slot_offset);
    std::memcpy(&fn, botw::guest_to_host<const void>(fn_ea), sizeof(fn));
    return botw::abi::call<R>(static_cast<u32>(fn), std::forward<ThisT>(this_arg),
                              std::forward<Args>(args)...);
#else
    (void)vtbl_obj;
    (void)vptr_offset;
    (void)slot_offset;
    (void)this_arg;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>)
        return R{};
#endif
}

inline f32 bitsToFloat(u32 bits) {
    f32 out = 0.0f;
    std::memcpy(&out, &bits, sizeof(out));
    return out;
}

inline f64 bitsToDouble(u64 bits) {
    f64 out = 0.0;
    std::memcpy(&out, &bits, sizeof(out));
    return out;
}

inline s32 floatToS32(f64 value) {
    if (std::isnan(value))
        return static_cast<s32>(0x80000000u);
    if (value >= 2147483647.0)
        return 0x7FFFFFFF;
    if (value <= -2147483648.0)
        return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

inline f64 floatToFctiwzDouble(f64 value) {
    u64 bits = 0xFFF8000000000000ull | static_cast<u32>(floatToS32(value));
    return bitsToDouble(bits);
}

inline u32 countLeadingZeros(u32 value) {
    return value ? static_cast<u32>(__builtin_clz(value)) : 32u;
}

inline u32 rotateLeft32(u32 value, u32 shift) {
    u32 s = shift & 31u;
    return s ? ((value << s) | (value >> (32u - s))) : value;
}

} // namespace uking::action::detail
