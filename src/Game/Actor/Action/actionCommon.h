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

template <typename T> inline T readField(const void* base, s32 offset) {
#if BOTW_GUEST_LAYOUT
    const auto* ptr = reinterpret_cast<const u8*>(base) + offset;
    be<T> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<T>(val);
#else
    (void)base;
    (void)offset;
    return T{};
#endif
}

template <typename R, typename... Args>
inline R vcallAt(const void* obj, s32 vptr_offset, s32 slot_offset, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    u32 vtbl = readField<u32>(obj, vptr_offset);
    be<u32> fn{};
    std::memcpy(&fn, botw_guest_mem + vtbl + static_cast<u32>(slot_offset), sizeof(fn));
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
