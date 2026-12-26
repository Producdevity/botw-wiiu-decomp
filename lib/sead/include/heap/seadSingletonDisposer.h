// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace sead {

// Destructor of the disposer that SEAD_SINGLETON_DISPOSER adds to a class. It destroys the
// singleton if the disposer is still registered.
//
// DtorOffset is the byte offset of the singleton's destructor in its vtable. VptrOffset is the
// offset of the vtable pointer in the singleton, which is not 0 if a base class without virtual
// functions comes first.
template <u32 VtblAddr, u32 DisposerPtrAddr, u32 InstancePtrAddr, u32 DtorOffset,
          u32 VptrOffset = 0>
[[maybe_unused]] void destroySingletonDisposer(void* self, s32 flags) {
    if (self == nullptr)
        return;

#if BOTW_GUEST_LAYOUT
    constexpr u32 kIDisposerDtorAddr = 0x030a5ab4u;
    constexpr u32 kOperatorDeleteAddr = 0x0308e6d0u;

    *reinterpret_cast<be<u32>*>(static_cast<u8*>(self) + 0x0c) = VtblAddr;
    auto* const disposer = botw::guest_to_host<gptr<void>>(DisposerPtrAddr);
    if (static_cast<void*>(*disposer) == self) {
        auto* const instance_ptr = botw::guest_to_host<gptr<u8>>(InstancePtrAddr);
        u8* const instance = *instance_ptr;
        *disposer = nullptr;
        const u32 vtable = *reinterpret_cast<const be<u32>*>(instance + VptrOffset);
        const u32 destructor = *botw::guest_to_host<const be<u32>>(vtable + DtorOffset);
        botw::abi::call<void>(destructor, instance, 2);
        *instance_ptr = nullptr;
    }
    botw::abi::call<void>(kIDisposerDtorAddr, self, 0);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDeleteAddr, self);
#else
    (void)flags;
#endif
}

} // namespace sead
