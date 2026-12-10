// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <cstring>
#include <utility>

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

namespace detail {

constexpr u32 kActionSetFinishedAddr = 0x030ea2ccu;
constexpr u32 kActionSetFailedAddr = 0x030ea2e0u;

inline void setFinished(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(kActionSetFinishedAddr, self);
}

inline void setFailed(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(kActionSetFailedAddr, self);
}

inline bool readBool(const be<bool>& v) {
#if BOTW_GUEST_LAYOUT
    return v.raw_be() != 0;
#else
    return v;
#endif
}

template <typename T> inline T* ptrOf(const gptr<T>& p) {
#if BOTW_GUEST_LAYOUT
    return p.get();
#else
    return p;
#endif
}

template <typename T> inline T readField(const void* base, s32 offset) {
#if BOTW_GUEST_LAYOUT
    u32 ea = botw::host_to_guest(base) + static_cast<u32>(offset);
    be<T> val{};
    std::memcpy(&val, botw::guest_to_host<const void>(ea), sizeof(val));
    return static_cast<T>(val);
#else
    (void)base;
    (void)offset;
    return T{};
#endif
}

template <typename T> inline void writeField(void* base, s32 offset, T value) {
#if BOTW_GUEST_LAYOUT
    u32 ea = botw::host_to_guest(base) + static_cast<u32>(offset);
    be<T> val(value);
    std::memcpy(botw::guest_to_host<void>(ea), &val, sizeof(val));
#else
    (void)base;
    (void)offset;
    (void)value;
#endif
}

template <typename T = void> inline T* fieldPtr(void* base, s32 offset) {
#if BOTW_GUEST_LAYOUT
    u32 ea = botw::host_to_guest(base) + static_cast<u32>(offset);
    return botw::guest_to_host<T>(ea);
#else
    (void)base;
    (void)offset;
    return nullptr;
#endif
}

template <typename T = void> inline const T* fieldPtr(const void* base, s32 offset) {
#if BOTW_GUEST_LAYOUT
    u32 ea = botw::host_to_guest(base) + static_cast<u32>(offset);
    return botw::guest_to_host<const T>(ea);
#else
    (void)base;
    (void)offset;
    return nullptr;
#endif
}

template <typename T = void> inline T* readPtr(const void* base, s32 offset) {
#if BOTW_GUEST_LAYOUT
    u32 raw = readField<u32>(base, offset);
    return raw ? botw::guest_to_host<T>(raw) : nullptr;
#else
    (void)base;
    (void)offset;
    return nullptr;
#endif
}

inline void writePtr(void* base, s32 offset, const void* ptr) {
#if BOTW_GUEST_LAYOUT
    writeField<u32>(base, offset, ptr ? botw::host_to_guest(ptr) : 0u);
#else
    (void)base;
    (void)offset;
    (void)ptr;
#endif
}

template <typename T = void> inline T* globalPtr(u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    return guest_addr ? botw::guest_to_host<T>(guest_addr) : nullptr;
#else
    (void)guest_addr;
    return nullptr;
#endif
}

template <typename T> inline T readGlobal(u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    be<T> val{};
    std::memcpy(&val, botw::guest_to_host<const void>(guest_addr), sizeof(val));
    return static_cast<T>(val);
#else
    (void)guest_addr;
    return T{};
#endif
}

template <typename T> inline void writeGlobal(u32 guest_addr, T value) {
#if BOTW_GUEST_LAYOUT
    be<T> val(value);
    std::memcpy(botw::guest_to_host<void>(guest_addr), &val, sizeof(val));
#else
    (void)guest_addr;
    (void)value;
#endif
}

template <typename T = void> inline T* readGlobalPtr(u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    u32 raw = readGlobal<u32>(guest_addr);
    return raw ? botw::guest_to_host<T>(raw) : nullptr;
#else
    (void)guest_addr;
    return nullptr;
#endif
}

template <typename R, typename... Args>
inline R vcallAt(const void* obj, s32 vptr_offset, s32 slot_offset, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    u32 vtbl = readField<u32>(obj, vptr_offset);
    be<u32> fn{};
    u32 fn_ea = vtbl + static_cast<u32>(slot_offset);
    std::memcpy(&fn, botw::guest_to_host<const void>(fn_ea), sizeof(fn));
    return botw::abi::call<R>(static_cast<u32>(fn), obj, std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptr_offset;
    (void)slot_offset;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>)
        return R{};
#endif
}

} // namespace detail

} // namespace uking::action
