#pragma once

#include "botw/mem.h"
#include "botw/types.h"

namespace botw {

// Typed reference to a Wii U global object at a fixed address in .data/.bss/.rodata.
// Under BOTW_NATIVE_LAYOUT=1, resolves to ordinary static host storage.
template <typename T, uint32_t GuestAddr> inline T& global_at() noexcept {
#if BOTW_GUEST_LAYOUT
    return *guest_to_host<T>(GuestAddr);
#else
    static T storage{};
    return storage;
#endif
}

template <typename T, uint32_t GuestAddr> inline T* global_ptr_at() noexcept {
#if BOTW_GUEST_LAYOUT
    return guest_to_host<T>(GuestAddr);
#else
    static T storage{};
    return &storage;
#endif
}

} // namespace botw
