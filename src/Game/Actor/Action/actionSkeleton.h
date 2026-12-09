// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <cstring>

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

constexpr u32 kOperatorNew = 0x0308e578u;
constexpr u32 kActionCtor = 0x0379468cu;

template <typename T, u32 VtableAddr, u32 BaseCtorAddr = kActionCtor,
          typename Base = ksys::act::ai::Action>
T* constructAction(T* self, const ksys::act::ai::ActionBase::InitArg& arg) {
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
    if constexpr (sizeof(T) > sizeof(Base)) {
        std::memset(reinterpret_cast<u8*>(self) + sizeof(Base), 0, sizeof(T) - sizeof(Base));
    }
    return self;
}

template <typename T, u32 VtableAddr, u32 BaseCtorAddr, u32 PadSize>
T* constructActionWithPad(T* self, const ksys::act::ai::ActionBase::InitArg& arg) {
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
    constexpr size_t base_end = sizeof(ksys::act::ai::Action) + PadSize;
    if constexpr (sizeof(T) > base_end) {
        std::memset(reinterpret_cast<u8*>(self) + base_end, 0, sizeof(T) - base_end);
    }
    return self;
}

} // namespace uking::action
