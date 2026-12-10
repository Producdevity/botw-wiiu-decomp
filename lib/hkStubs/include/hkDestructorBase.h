// Verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace hk {

#if BOTW_GUEST_LAYOUT
inline constexpr u32 kMemoryRouterPtrAddr = 0x105baf54u;
inline constexpr u32 kTlsKeyAddr = 0x1045cc14u;
inline constexpr u32 kTlsGetAddr = 0x04005288u;
#endif

struct HkArrayBase {
    gptr<void> mData;
    be<s32> mSize;
    be<u32> mCapacityAndFlags;

    void clearAndFree(u32 elem_size, bool mask_cap) {
        mSize = 0;
        const u32 cap = mCapacityAndFlags;
        if ((cap & 0x80000000u) == 0u) {
#if BOTW_GUEST_LAYOUT
            auto* router_slot = botw::guest_to_host<be<u32>>(kMemoryRouterPtrAddr);
            const u32 router = *router_slot;
            const u32 vtbl = *botw::guest_to_host<be<u32>>(router);
            const u32 free_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x2cu);
            const u32 count = mask_cap ? (cap & 0x3fffffffu) : cap;
            botw::abi::call<void>(free_fn, kMemoryRouterPtrAddr, mData.raw(), count * elem_size);
#else
            (void)elem_size;
            (void)mask_cap;
#endif
        }
        mData = nullptr;
        mCapacityAndFlags = 0x80000000u;
    }
};
BOTW_CHECK_SIZE(HkArrayBase, 0x0c);

struct HkReferencedObjectHeader {
    gptr<const void> mVtable;
    be<u32> mMemSizeAndFlags;
};
BOTW_CHECK_SIZE(HkReferencedObjectHeader, 0x08);

[[maybe_unused]] inline void freeHkReferencedObject(u8* self, u32 flags, u32 fallback_mem_size) {
    if ((flags & 1u) == 0u)
        return;
#if BOTW_GUEST_LAYOUT
    const u32 tls = botw::abi::call<u32>(kTlsGetAddr, kTlsKeyAddr);
    const u32 tls_obj = *botw::guest_to_host<be<u32>>(tls);
    const u32 heap = *botw::guest_to_host<be<u32>>(tls_obj + 0x2cu);
    const u32 heap_vtbl = *botw::guest_to_host<be<u32>>(heap);
    const u32 free_fn = *botw::guest_to_host<be<u32>>(heap_vtbl + 0x1cu);
    const auto* hdr = reinterpret_cast<const HkReferencedObjectHeader*>(self);
    u32 mem_size = static_cast<u32>(hdr->mMemSizeAndFlags) >> 16;
    if (mem_size == 0xffffu)
        mem_size = fallback_mem_size;
    botw::abi::call<void>(free_fn, heap, self, mem_size);
#else
    (void)self;
    (void)fallback_mem_size;
#endif
}

[[maybe_unused]] inline void releaseHkRefField(u8* field_addr) {
    if (field_addr == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    const u32 ptr = *reinterpret_cast<const be<u32>*>(field_addr);
    if (ptr != 0u) {
        auto* ref_word = botw::guest_to_host<be<u32>>(ptr + 4u);
        const u32 word = *ref_word;
        if ((word >> 16) != 0u) {
            const u16 ref_cnt = static_cast<u16>(word & 0xffffu);
            const u16 new_cnt = static_cast<u16>(ref_cnt - 1u);
            *ref_word = (word & 0xffff0000u) | static_cast<u32>(new_cnt);
            if (new_cnt == 0u) {
                const u32 vtbl = *botw::guest_to_host<be<u32>>(ptr);
                const u32 release_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x24u);
                botw::abi::call<void>(release_fn, ptr);
            }
        }
    }
    *reinterpret_cast<be<u32>*>(field_addr) = 0u;
#endif
}

[[maybe_unused]] inline void clearHkArrayField(u8* field_addr, u32 elem_size, bool mask_cap) {
    auto* arr = reinterpret_cast<HkArrayBase*>(field_addr);
    if (arr != nullptr)
        arr->clearAndFree(elem_size, mask_cap);
}

[[maybe_unused]] inline void callHkSubDtor(u8* field_addr, u32 dtor_addr, u32 flags = 2u) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(dtor_addr, field_addr, flags);
#else
    (void)field_addr;
    (void)dtor_addr;
    (void)flags;
#endif
}

[[maybe_unused]] inline void writeHkVtbl(u8* self, u32 off, u32 vtbl_addr) {
    *reinterpret_cast<be<u32>*>(self + off) = vtbl_addr;
}

} // namespace hk
