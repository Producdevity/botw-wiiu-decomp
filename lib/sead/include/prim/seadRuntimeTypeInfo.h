// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/globals.h"

namespace sead {

namespace RuntimeTypeInfo {

struct Interface {
    gptr<const void> mVtable;
};
BOTW_CHECK_SIZE(Interface, 4);

// Wii U GHS initializes function-local static RuntimeTypeInfo singletons with a 32-bit guard
// word and a 4-byte Interface slot holding the type-info vtable pointer.
inline const Interface* initGuarded(u32 guard_addr, u32 slot_addr, u32 vtbl_addr) {
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(guard_addr);
    auto* slot = botw::guest_to_host<Interface>(slot_addr);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        slot->mVtable = gptr<const void>::from_raw(vtbl_addr);
    }
    return slot;
#else
    (void)guard_addr;
    (void)slot_addr;
    (void)vtbl_addr;
    static Interface native_slot{};
    return &native_slot;
#endif
}

template <u32 GuardAddr, u32 SlotAddr, u32 VtblAddr> struct TypeNode {
    static const Interface* get() { return initGuarded(GuardAddr, SlotAddr, VtblAddr); }
};

template <typename... Nodes> inline bool checkChain(const Interface* type) {
    bool matched = false;
    ((matched = matched || (type == Nodes::get())), ...);
    return matched;
}

} // namespace RuntimeTypeInfo

class Heap;

} // namespace sead
