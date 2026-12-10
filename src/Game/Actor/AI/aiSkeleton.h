// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <cstring>

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

inline constexpr u32 kOperatorNew = 0x0308e578u;
inline constexpr u32 kAiCtor = 0x037b7cf0u;
inline constexpr u32 kAiDtor = 0x037b7d90u;

template <typename T, u32 BaseCtorAddr, u32 VtableAddr, size_t PadBytes = 0>
T* constructAiZero(T* self, const ksys::act::ai::ActionBase::InitArg& arg) {
    if (!self) {
        self = botw::abi::call<T*>(kOperatorNew, static_cast<u32>(sizeof(T)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(BaseCtorAddr, self, &arg);
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(VtableAddr);
#else
    (void)VtableAddr;
#endif
    if constexpr (PadBytes > 0) {
        std::memset(reinterpret_cast<u8*>(self) + sizeof(T) - PadBytes, 0, PadBytes);
    } else if constexpr (BaseCtorAddr == kAiCtor && sizeof(T) > sizeof(ksys::act::ai::Ai)) {
        constexpr size_t base_sz = sizeof(ksys::act::ai::Ai);
        std::memset(reinterpret_cast<u8*>(self) + base_sz, 0, sizeof(T) - base_sz);
    }
    return self;
}

template <u32 FnOffset> bool forwardChildBool(const ksys::act::ai::ActionBase* self) {
    auto* child = self->vcallGetCurrentChild();
#if BOTW_GUEST_LAYOUT
    u32 fn = *botw::guest_to_host<be<u32>>(child->mVtable.raw() + FnOffset);
    return botw::abi::call<bool>(fn, child);
#else
    (void)child;
    return false;
#endif
}

template <u8 FlagBit, u32 FnOffset> bool forwardOrFlagBool(const ksys::act::ai::ActionBase* self) {
    if (self->mFlags.isOn(FlagBit))
        return true;
    return forwardChildBool<FnOffset>(self);
}

inline void aiPostLeave(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x037b7cd4u, self, 0xFFFFu);
}

inline bool aiHandlePendingChildChange(ksys::act::ai::Ai* self) {
    return botw::abi::call<bool>(0x037b7e9cu, self, static_cast<u32>(self->mPendingChildIdx), 0u);
}

template <typename R, u32 FnOffset, typename... Args>
R vcallSelf(const ksys::act::ai::ActionBase* self, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 fn = *botw::guest_to_host<be<u32>>(self->mVtable.raw() + FnOffset);
    return botw::abi::call<R>(fn, self, std::forward<Args>(args)...);
#else
    (void)self;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>)
        return R{};
#endif
}

struct ActorRootAiView {
    BOTW_PAD(0x00, 0xac);
    be<s32> mStatus{};
};
BOTW_CHECK_OFFSET(ActorRootAiView, mStatus, 0xac);

struct ActorXLinkView {
    BOTW_PAD(0x00, 0x90);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(ActorXLinkView, mFlags, 0x90);

struct ActorComponent3b0View {
    BOTW_PAD(0x00, 0x10);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(ActorComponent3b0View, mFlags, 0x10);

struct ActorStateView {
    BOTW_PAD(0x00, 0x364);
    be<u32> mActorFlags2{};
    BOTW_PAD(0x368, 0x28);
    gptr<ActorRootAiView> mRootAi{};
    BOTW_PAD(0x394, 0x4);
    gptr<ActorXLinkView> mXLink{};
    BOTW_PAD(0x39c, 0x14);
    gptr<ActorComponent3b0View> mComponent3b0{};
};
BOTW_CHECK_OFFSET(ActorStateView, mActorFlags2, 0x364);
BOTW_CHECK_OFFSET(ActorStateView, mRootAi, 0x390);
BOTW_CHECK_OFFSET(ActorStateView, mXLink, 0x398);
BOTW_CHECK_OFFSET(ActorStateView, mComponent3b0, 0x3b0);

inline ActorStateView* actorState(ksys::act::Actor* actor) {
    return reinterpret_cast<ActorStateView*>(actor);
}

} // namespace uking::ai
