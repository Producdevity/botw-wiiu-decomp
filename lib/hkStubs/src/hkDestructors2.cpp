// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kHkMemoryRouterPtrAddr = 0x105baf54u;
constexpr u32 kHkTlsKeyAddr = 0x1045cc14u;
constexpr u32 kHkTlsGetAddr = 0x04005288u;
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
            auto* router_slot = botw::guest_to_host<be<u32>>(kHkMemoryRouterPtrAddr);
            const u32 router = *router_slot;
            const u32 vtbl = *botw::guest_to_host<be<u32>>(router);
            const u32 free_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x2cu);
            const u32 count = mask_cap ? (cap & 0x3fffffffu) : cap;
            botw::abi::call<void>(free_fn, kHkMemoryRouterPtrAddr, mData.raw(), count * elem_size);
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
    const u32 tls = botw::abi::call<u32>(kHkTlsGetAddr, kHkTlsKeyAddr);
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

template <u32 Off1, u32 ElemSize1, u32 Off2, u32 ElemSize2, u32 BaseDtorAddr, u32 FallbackMemSize>
[[maybe_unused]] void destroyHkObject2ArraySubMasked(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    auto* arr1 = reinterpret_cast<HkArrayBase*>(self + Off1);
    if (arr1 != nullptr)
        arr1->clearAndFree(ElemSize1, false);
    auto* arr2 = reinterpret_cast<HkArrayBase*>(self + Off2);
    if (arr2 != nullptr)
        arr2->clearAndFree(ElemSize2, true);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(BaseDtorAddr, self, 0u);
#else
    (void)BaseDtorAddr;
#endif
    freeHkReferencedObject(self, flags, FallbackMemSize);
}

template <u32 O1, u32 D1, u32 O2, u32 D2, u32 O3, u32 D3, u32 O4, u32 D4, u32 RefOff, u32 O5,
          u32 D5, u32 FallbackMemSize>
[[maybe_unused]] void destroyHkObject4SubRef(u8* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(D1, self + O1, 2u);
    botw::abi::call<void>(D2, self + O2, 2u);
    botw::abi::call<void>(D3, self + O3, 2u);
    botw::abi::call<void>(D4, self + O4, 2u);
    releaseHkRefField(self + RefOff);
    botw::abi::call<void>(D5, self + O5, 2u);
#else
    (void)O1;
    (void)D1;
    (void)O2;
    (void)D2;
    (void)O3;
    (void)D3;
    (void)O4;
    (void)D4;
    (void)RefOff;
    (void)O5;
    (void)D5;
#endif
    freeHkReferencedObject(self, flags, FallbackMemSize);
}

template <u32 FallbackMemSize> [[maybe_unused]] void destroyHkObject(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    freeHkReferencedObject(self, flags, FallbackMemSize);
}

template <u32 RouterPtrAddr, u32 Fn1Addr, u32 Fn2Addr, u32 ObjSize>
[[maybe_unused]] void destroyHkRouterBase(u8* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn1Addr, self, RouterPtrAddr);
    botw::abi::call<void>(Fn2Addr, self, 0u);
    if ((flags & 1u) != 0u) {
        const u32 tls = botw::abi::call<u32>(kHkTlsGetAddr, kHkTlsKeyAddr);
        const u32 tls_obj = *botw::guest_to_host<be<u32>>(tls);
        const u32 heap = *botw::guest_to_host<be<u32>>(tls_obj + 0x2cu);
        const u32 heap_vtbl = *botw::guest_to_host<be<u32>>(heap);
        const u32 free_fn = *botw::guest_to_host<be<u32>>(heap_vtbl + 0x1cu);
        botw::abi::call<void>(free_fn, heap, self, ObjSize);
    }
#else
    (void)RouterPtrAddr;
    (void)Fn1Addr;
    (void)Fn2Addr;
    (void)ObjSize;
    (void)flags;
#endif
}

template <u32 OffA, u32 OffB, u32 FallbackMemSize>
[[maybe_unused]] void destroyHkRefPair(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    releaseHkRefField(self + OffA);
    releaseHkRefField(self + OffB);
    freeHkReferencedObject(self, flags, FallbackMemSize);
}

template <u32 OffA, u32 OffB, u32 OffC, u32 FallbackMemSize>
[[maybe_unused]] void destroyHkRefTriple(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    releaseHkRefField(self + OffA);
    releaseHkRefField(self + OffB);
    releaseHkRefField(self + OffC);
    freeHkReferencedObject(self, flags, FallbackMemSize);
}

template <u32 VtblAddr, u32 RefOff1, u32 RefOff2, u32 SubOff, u32 SubDtorAddr, u32 FallbackMemSize>
[[maybe_unused]] void destroyHkVtbl2RefSub(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    *reinterpret_cast<be<u32>*>(self) = VtblAddr;
    releaseHkRefField(self + RefOff1);
    releaseHkRefField(self + RefOff2);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(SubDtorAddr, self + SubOff, 2u);
#else
    (void)SubOff;
    (void)SubDtorAddr;
#endif
    freeHkReferencedObject(self, flags, FallbackMemSize);
}

} // namespace

BOTW_EXPORT(0x03d246a4,
            &destroyHkObject2ArraySubMasked<0x78u, 512u, 0x6cu, 384u, 0x03e2ba94u, 132u>);
BOTW_EXPORT(0x03d2909c,
            &destroyHkObject2ArraySubMasked<0x78u, 1024u, 0x6cu, 640u, 0x03e2ba94u, 132u>);
BOTW_EXPORT(0x03d42464,
            &destroyHkObject2ArraySubMasked<0x74u, 512u, 0x68u, 384u, 0x03e2a1b4u, 128u>);
BOTW_EXPORT(0x03d48108,
            &destroyHkObject2ArraySubMasked<0x74u, 1024u, 0x68u, 640u, 0x03e2a1b4u, 128u>);
BOTW_EXPORT(0x04239498, &destroyHkObject2ArraySubMasked<0x1cu, 16u, 0x10u, 192u, 0x03cf0f34u, 40u>);
BOTW_EXPORT(0x04241374,
            &destroyHkObject4SubRef<0x3cu, 0x03f9c210u, 0x30u, 0x03f9c210u, 0x24u, 0x03f9c210u,
                                    0x18u, 0x03f9c210u, 0x0cu, 0x08u, 0x03f9c210u, 64u>);
BOTW_EXPORT(0x04242450,
            &destroyHkObject4SubRef<0x3cu, 0x03f9c210u, 0x30u, 0x03f9c210u, 0x24u, 0x03f9c210u,
                                    0x18u, 0x03f9c210u, 0x0cu, 0x08u, 0x03f9c210u, 76u>);
BOTW_EXPORT(0x0424407c,
            &destroyHkObject4SubRef<0x34u, 0x03f9c210u, 0x28u, 0x03f9c210u, 0x1cu, 0x03f9c210u,
                                    0x14u, 0x03f9c210u, 0x0cu, 0x08u, 0x03f9c210u, 96u>);
BOTW_EXPORT(0x042441ac,
            &destroyHkObject4SubRef<0x38u, 0x03f9c210u, 0x2cu, 0x03f9c210u, 0x20u, 0x03f9c210u,
                                    0x14u, 0x03f9c210u, 0x0cu, 0x08u, 0x03f9c210u, 72u>);
BOTW_EXPORT(0x042446fc,
            &destroyHkObject4SubRef<0x34u, 0x03f9c210u, 0x28u, 0x03f9c210u, 0x20u, 0x03f9c210u,
                                    0x14u, 0x03f9c210u, 0x0cu, 0x08u, 0x03f9c210u, 56u>);
BOTW_EXPORT(0x03cefb44, &destroyHkObject<240u>);
BOTW_EXPORT(0x03e97808, &destroyHkObject<8u>);
BOTW_EXPORT(0x04000534, &destroyHkObject<48u>);
BOTW_EXPORT(0x0408500c, &destroyHkObject<44u>);
BOTW_EXPORT(0x040c9514, &destroyHkObject<28u>);
BOTW_EXPORT(0x040dabe4, &destroyHkObject<576u>);
BOTW_EXPORT(0x0410d954, &destroyHkObject<16u>);
BOTW_EXPORT(0x04201f60, &destroyHkObject<24u>);
BOTW_EXPORT(0x04341b2c, &destroyHkObject<8u>);
BOTW_EXPORT(0x03eb1594, &destroyHkRouterBase<0x105bf378u, 0x03e5bf24u, 0x03e5b44cu, 12u>);
BOTW_EXPORT(0x03eef3b0, &destroyHkRouterBase<0x105bf378u, 0x03e5bf24u, 0x03e5b44cu, 12u>);
BOTW_EXPORT(0x03eef7d8, &destroyHkRouterBase<0x105bf378u, 0x03e5bf24u, 0x03e5b44cu, 12u>);
BOTW_EXPORT(0x03ff0c7c, &destroyHkRouterBase<0x105bf378u, 0x03e5bf24u, 0x03e5b44cu, 12u>);
BOTW_EXPORT(0x04029e00, &destroyHkRouterBase<0x105bf378u, 0x03e5bf24u, 0x03e5b44cu, 12u>);
BOTW_EXPORT(0x04089dc8, &destroyHkRouterBase<0x105bf378u, 0x03e5bf24u, 0x03e5b44cu, 12u>);
BOTW_EXPORT(0x040c7474, &destroyHkRouterBase<0x105bf378u, 0x03e5bf24u, 0x03e5b44cu, 12u>);
BOTW_EXPORT(0x040deee8, &destroyHkRouterBase<0x105bf378u, 0x03e5bf24u, 0x03e5b44cu, 12u>);
BOTW_EXPORT(0x03ee19c0, &destroyHkRefPair<0x0cu, 0x08u, 16u>);
BOTW_EXPORT(0x03f08f10, &destroyHkRefPair<0x0cu, 0x08u, 16u>);
BOTW_EXPORT(0x04279b8c, &destroyHkRefPair<0x0cu, 0x08u, 16u>);
BOTW_EXPORT(0x03f06e20, &destroyHkRefTriple<0x10u, 0x0cu, 0x08u, 24u>);
BOTW_EXPORT(0x0432bec8, &destroyHkVtbl2RefSub<0x1045cb98u, 0x18u, 0x1cu, 0x14u, 0x03f9c210u, 64u>);
BOTW_EXPORT(0x0432cd20, &destroyHkVtbl2RefSub<0x1045cb98u, 0x18u, 0x1cu, 0x14u, 0x03f9c210u, 96u>);
BOTW_EXPORT(0x0432f648, &destroyHkVtbl2RefSub<0x1045cb98u, 0x18u, 0x1cu, 0x14u, 0x03f9c210u, 96u>);
