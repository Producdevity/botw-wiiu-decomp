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

    void clearAndFree(u32 elem_size) {
        mSize = 0;
        const u32 cap = mCapacityAndFlags;
        if ((cap & 0x80000000u) == 0u) {
#if BOTW_GUEST_LAYOUT
            auto* router_slot = botw::guest_to_host<be<u32>>(kHkMemoryRouterPtrAddr);
            const u32 router = *router_slot;
            const u32 vtbl = *botw::guest_to_host<be<u32>>(router);
            const u32 free_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x2cu);
            botw::abi::call<void>(free_fn, kHkMemoryRouterPtrAddr, mData.raw(), cap * elem_size);
#else
            (void)elem_size;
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

template <u32 Offset, u32 ElemSize, u32 FallbackMemSize>
void destroyHkObject1Array(u8* self, u32 flags) {
    if (self == nullptr)
        return;

    auto* arr = reinterpret_cast<HkArrayBase*>(self + Offset);
    if (arr != nullptr)
        arr->clearAndFree(ElemSize);

    freeHkReferencedObject(self, flags, FallbackMemSize);
}

template <u32 Offset1, u32 ElemSize1, u32 Offset2, u32 ElemSize2, u32 FallbackMemSize>
void destroyHkObject2Array(u8* self, u32 flags) {
    if (self == nullptr)
        return;

    auto* arr1 = reinterpret_cast<HkArrayBase*>(self + Offset1);
    if (arr1 != nullptr)
        arr1->clearAndFree(ElemSize1);

    auto* arr2 = reinterpret_cast<HkArrayBase*>(self + Offset2);
    if (arr2 != nullptr)
        arr2->clearAndFree(ElemSize2);

    freeHkReferencedObject(self, flags, FallbackMemSize);
}

template <u32 ElemSize, u32 ObjSize> void destroyHkArray(HkArrayBase* self, u32 flags) {
    if (self == nullptr)
        return;

    self->clearAndFree(ElemSize);
    if ((flags & 1u) != 0u) {
#if BOTW_GUEST_LAYOUT
        const u32 tls = botw::abi::call<u32>(kHkTlsGetAddr, kHkTlsKeyAddr);
        const u32 tls_obj = *botw::guest_to_host<be<u32>>(tls);
        const u32 heap = *botw::guest_to_host<be<u32>>(tls_obj + 0x2cu);
        const u32 heap_vtbl = *botw::guest_to_host<be<u32>>(heap);
        const u32 free_fn = *botw::guest_to_host<be<u32>>(heap_vtbl + 0x1cu);
        botw::abi::call<void>(free_fn, heap, self, ObjSize);
#endif
    }
}

template <u32 RouterAddr, u32 ElemSize, u32 ObjSize>
void destroyHkArrayRouter(HkArrayBase* self, u32 flags) {
    if (self == nullptr)
        return;

    self->mSize = 0;
    const u32 cap = self->mCapacityAndFlags;
    if ((cap & 0x80000000u) == 0u) {
#if BOTW_GUEST_LAYOUT
        auto* router_slot = botw::guest_to_host<be<u32>>(RouterAddr);
        const u32 router = *router_slot;
        const u32 vtbl = *botw::guest_to_host<be<u32>>(router);
        const u32 free_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x2cu);
        botw::abi::call<void>(free_fn, RouterAddr, self->mData.raw(), cap * ElemSize);
#endif
    }
    self->mData = nullptr;
    self->mCapacityAndFlags = 0x80000000u;

    if ((flags & 1u) != 0u) {
#if BOTW_GUEST_LAYOUT
        const u32 tls = botw::abi::call<u32>(kHkTlsGetAddr, kHkTlsKeyAddr);
        const u32 tls_obj = *botw::guest_to_host<be<u32>>(tls);
        const u32 heap = *botw::guest_to_host<be<u32>>(tls_obj + 0x2cu);
        const u32 heap_vtbl = *botw::guest_to_host<be<u32>>(heap);
        const u32 free_fn = *botw::guest_to_host<be<u32>>(heap_vtbl + 0x1cu);
        botw::abi::call<void>(free_fn, heap, self, ObjSize);
#endif
    }
}

template <u32 Offset, u32 ElemSize, u32 FallbackMemSize>
void destroyHkObject1ArrayMasked(u8* self, u32 flags) {
    if (self == nullptr)
        return;

    auto* arr = reinterpret_cast<HkArrayBase*>(self + Offset);
    if (arr != nullptr) {
        arr->mSize = 0;
        const u32 cap = arr->mCapacityAndFlags;
        if ((cap & 0x80000000u) == 0u) {
#if BOTW_GUEST_LAYOUT
            auto* router_slot = botw::guest_to_host<be<u32>>(kHkMemoryRouterPtrAddr);
            const u32 router = *router_slot;
            const u32 vtbl = *botw::guest_to_host<be<u32>>(router);
            const u32 free_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x2cu);
            botw::abi::call<void>(free_fn, kHkMemoryRouterPtrAddr, arr->mData.raw(),
                                  (cap & 0x3fffffffu) * ElemSize);
#endif
        }
        arr->mData = nullptr;
        arr->mCapacityAndFlags = 0x80000000u;
    }

    freeHkReferencedObject(self, flags, FallbackMemSize);
}

template <u32 VtblOffset, u32 VtblAddr, u32 FallbackMemSize>
void destroyHkObjectVtbl(u8* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(self + VtblOffset) = VtblAddr;
#else
    (void)VtblOffset;
    (void)VtblAddr;
#endif
    freeHkReferencedObject(self, flags, FallbackMemSize);
}

template <u32 SubOffset, u32 SubDtorAddr, u32 FallbackMemSize>
void destroyHkObjectSub(u8* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(SubDtorAddr, self + SubOffset, 2u);
#else
    (void)SubOffset;
    (void)SubDtorAddr;
#endif
    freeHkReferencedObject(self, flags, FallbackMemSize);
}

[[maybe_unused]] inline void releaseHkRefField(u8* field_addr, bool clear_field = true) {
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
    if (clear_field)
        *reinterpret_cast<be<u32>*>(field_addr) = 0u;
#else
    (void)clear_field;
#endif
}

template <u32 OffsetA, u32 OffsetB, u32 FallbackMemSize>
void destroyHkRefPair(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    releaseHkRefField(self + OffsetA);
    releaseHkRefField(self + OffsetB);
    freeHkReferencedObject(self, flags, FallbackMemSize);
}

template <u32 Offset, u32 FallbackMemSize> void destroyHkRefSingle(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    releaseHkRefField(self + Offset);
    freeHkReferencedObject(self, flags, FallbackMemSize);
}

template <u32 RouterPtrAddr, u32 ElemSize, u32 ObjSize>
void destroyHkArrayMaskedRouter(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    auto* arr = reinterpret_cast<HkArrayBase*>(self);
    arr->mSize = 0;
    const u32 cap = arr->mCapacityAndFlags;
    if ((cap & 0x80000000u) == 0u) {
#if BOTW_GUEST_LAYOUT
        auto* router_slot = botw::guest_to_host<be<u32>>(RouterPtrAddr);
        const u32 router = *router_slot;
        const u32 vtbl = *botw::guest_to_host<be<u32>>(router);
        const u32 free_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x2cu);
        botw::abi::call<void>(free_fn, RouterPtrAddr, arr->mData.raw(),
                              (cap & 0x3fffffffu) * ElemSize);
#else
        (void)RouterPtrAddr;
        (void)ElemSize;
#endif
    }
    arr->mData = nullptr;
    arr->mCapacityAndFlags = 0x80000000u;

    if ((flags & 1u) != 0u) {
#if BOTW_GUEST_LAYOUT
        const u32 tls = botw::abi::call<u32>(kHkTlsGetAddr, kHkTlsKeyAddr);
        const u32 tls_obj = *botw::guest_to_host<be<u32>>(tls);
        const u32 heap = *botw::guest_to_host<be<u32>>(tls_obj + 0x2cu);
        const u32 heap_vtbl = *botw::guest_to_host<be<u32>>(heap);
        const u32 free_fn = *botw::guest_to_host<be<u32>>(heap_vtbl + 0x1cu);
        botw::abi::call<void>(free_fn, heap, self, ObjSize);
#else
        (void)ObjSize;
#endif
    }
}

template <u32 Off1, u32 ElemSize1, u32 Off2, u32 ElemSize2, u32 BaseDtorAddr, u32 FallbackMemSize>
void destroyHkObject2ArraySub(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    auto* arr1 = reinterpret_cast<HkArrayBase*>(self + Off1);
    if (arr1 != nullptr)
        arr1->clearAndFree(ElemSize1);
    auto* arr2 = reinterpret_cast<HkArrayBase*>(self + Off2);
    if (arr2 != nullptr)
        arr2->clearAndFree(ElemSize2);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(BaseDtorAddr, self, 0u);
#else
    (void)BaseDtorAddr;
#endif
    freeHkReferencedObject(self, flags, FallbackMemSize);
}

template <u32 Off1, u32 ElemSize1, u32 Off2, u32 ElemSize2, u32 FallbackMemSize>
void destroyHkObject2ArrayMasked(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    auto* arr1 = reinterpret_cast<HkArrayBase*>(self + Off1);
    if (arr1 != nullptr) {
        arr1->mSize = 0;
        const u32 cap = arr1->mCapacityAndFlags;
        if ((cap & 0x80000000u) == 0u) {
#if BOTW_GUEST_LAYOUT
            auto* router_slot = botw::guest_to_host<be<u32>>(kHkMemoryRouterPtrAddr);
            const u32 router = *router_slot;
            const u32 vtbl = *botw::guest_to_host<be<u32>>(router);
            const u32 free_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x2cu);
            botw::abi::call<void>(free_fn, kHkMemoryRouterPtrAddr, arr1->mData.raw(),
                                  (cap & 0x3fffffffu) * ElemSize1);
#else
            (void)ElemSize1;
#endif
        }
        arr1->mData = nullptr;
        arr1->mCapacityAndFlags = 0x80000000u;
    }
    auto* arr2 = reinterpret_cast<HkArrayBase*>(self + Off2);
    if (arr2 != nullptr)
        arr2->clearAndFree(ElemSize2);
    freeHkReferencedObject(self, flags, FallbackMemSize);
}

template <u32 VtblOff, u32 VtblAddr, u32 RefOff, u32 FallbackMemSize>
void destroyHkObjectVtblRef(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    if (self + VtblOff != nullptr) {
#if BOTW_GUEST_LAYOUT
        *reinterpret_cast<be<u32>*>(self + VtblOff) = VtblAddr;
#else
        (void)VtblAddr;
#endif
        releaseHkRefField(self + RefOff, false);
    }
    freeHkReferencedObject(self, flags, FallbackMemSize);
}

template <u32 ArrOff, u32 ElemSize, u32 SubOff, u32 SubDtorAddr, u32 FallbackMemSize>
void destroyHkObject1ArraySub(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    auto* arr = reinterpret_cast<HkArrayBase*>(self + ArrOff);
    if (arr != nullptr)
        arr->clearAndFree(ElemSize);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(SubDtorAddr, self + SubOff, 2u);
#else
    (void)SubOff;
    (void)SubDtorAddr;
#endif
    freeHkReferencedObject(self, flags, FallbackMemSize);
}

} // namespace

BOTW_EXPORT(0x03ced610, &destroyHkObject1Array<0x08u, 4u, 32u>);
BOTW_EXPORT(0x03edbad4, &destroyHkObject1Array<0x14u, 4u, 40u>);
BOTW_EXPORT(0x0400a848, &destroyHkObject1Array<0x30u, 4u, 64u>);
BOTW_EXPORT(0x0400a918, &destroyHkObject1Array<0x30u, 4u, 64u>);
BOTW_EXPORT(0x04034394, &destroyHkObject1Array<0x10u, 4u, 28u>);
BOTW_EXPORT(0x04034464, &destroyHkObject1Array<0x10u, 4u, 28u>);
BOTW_EXPORT(0x041c3330, &destroyHkObject1Array<0x08u, 4u, 20u>);
BOTW_EXPORT(0x041c7268, &destroyHkObject1Array<0x08u, 4u, 20u>);
BOTW_EXPORT(0x041c883c, &destroyHkObject1Array<0x08u, 4u, 24u>);
BOTW_EXPORT(0x041c8a70, &destroyHkObject1Array<0x08u, 4u, 20u>);
BOTW_EXPORT(0x041c8ca4, &destroyHkObject1Array<0x08u, 4u, 20u>);
BOTW_EXPORT(0x041c8ef8, &destroyHkObject1Array<0x08u, 4u, 24u>);
BOTW_EXPORT(0x041c9148, &destroyHkObject1Array<0x08u, 4u, 24u>);
BOTW_EXPORT(0x041c9380, &destroyHkObject1Array<0x08u, 4u, 20u>);
BOTW_EXPORT(0x041c95d0, &destroyHkObject1Array<0x08u, 4u, 24u>);
BOTW_EXPORT(0x04220354, &destroyHkObject1Array<0x20u, 1u, 160u>);
BOTW_EXPORT(0x0422274c, &destroyHkObject1Array<0x0cu, 16u, 208u>);
BOTW_EXPORT(0x0424029c, &destroyHkObject1Array<0x08u, 4u, 20u>);
BOTW_EXPORT(0x0424036c, &destroyHkObject1Array<0x08u, 4u, 20u>);
BOTW_EXPORT(0x0424043c, &destroyHkObject1Array<0x08u, 4u, 20u>);
BOTW_EXPORT(0x0424050c, &destroyHkObject1Array<0x08u, 4u, 20u>);
BOTW_EXPORT(0x0424359c, &destroyHkObject1Array<0x08u, 4u, 20u>);
BOTW_EXPORT(0x0424366c, &destroyHkObject1Array<0x08u, 4u, 20u>);
BOTW_EXPORT(0x04243cf4, &destroyHkObject1Array<0x08u, 4u, 20u>);
BOTW_EXPORT(0x04243dc4, &destroyHkObject1Array<0x08u, 4u, 20u>);
BOTW_EXPORT(0x04243e94, &destroyHkObject1Array<0x08u, 4u, 20u>);
BOTW_EXPORT(0x042462a0, &destroyHkObject1Array<0x34u, 16u, 80u>);
BOTW_EXPORT(0x04246624, &destroyHkObject1Array<0x08u, 4u, 20u>);
BOTW_EXPORT(0x0424676c, &destroyHkObject1Array<0x34u, 16u, 64u>);
BOTW_EXPORT(0x04246a18, &destroyHkObject1Array<0x34u, 16u, 80u>);
BOTW_EXPORT(0x042744f8, &destroyHkObject1Array<0x08u, 64u, 64u>);
BOTW_EXPORT(0x0427ecb4, &destroyHkObject1Array<0x08u, 64u, 64u>);
BOTW_EXPORT(0x0429c6dc, &destroyHkObject1Array<0x08u, 32u, 20u>);
BOTW_EXPORT(0x0429f5f0, &destroyHkObject1Array<0x08u, 4u, 3456u>);
BOTW_EXPORT(0x042e37cc, &destroyHkObject1Array<0x0cu, 2u, 24u>);
BOTW_EXPORT(0x042e389c, &destroyHkObject1Array<0x0cu, 2u, 24u>);
BOTW_EXPORT(0x0431b790, &destroyHkObject1Array<0x20u, 1u, 48u>);
BOTW_EXPORT(0x0431b860, &destroyHkObject1Array<0x20u, 1u, 48u>);
BOTW_EXPORT(0x04326898, &destroyHkObject1Array<0x20u, 1u, 48u>);
BOTW_EXPORT(0x04338f50, &destroyHkObject1Array<0x10u, 1u, 28u>);
BOTW_EXPORT(0x0433e050, &destroyHkObject1Array<0x10u, 1u, 36u>);
BOTW_EXPORT(0x04340e6c, &destroyHkObject1Array<0x18cu, 1u, 424u>);
BOTW_EXPORT(0x04342764, &destroyHkObject1Array<0x08u, 1u, 20u>);
BOTW_EXPORT(0x04342a78, &destroyHkObject1Array<0x08u, 1u, 20u>);
BOTW_EXPORT(0x04343548, &destroyHkObject1Array<0x08u, 4u, 20u>);

BOTW_EXPORT(0x03ceb248, &destroyHkObject2Array<0x14u, 64u, 0x08u, 64u, 32u>);
BOTW_EXPORT(0x03e5e2f4, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x03e5f094, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x03e66b40, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x03e70098, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x03e714f8, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x03e72414, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x03e730c4, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x03e8ae3c, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x03eb7aac, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x03ed3570, &destroyHkObject2Array<0x5cu, 32u, 0x50u, 32u, 112u>);
BOTW_EXPORT(0x03edad38, &destroyHkObject2Array<0x30u, 4u, 0x20u, 16u, 176u>);
BOTW_EXPORT(0x03edcbd8, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x03ede35c, &destroyHkObject2Array<0x14u, 4u, 0x08u, 16u, 80u>);
BOTW_EXPORT(0x03ee1248, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x03ef127c, &destroyHkObject2Array<0x30u, 4u, 0x20u, 16u, 144u>);
BOTW_EXPORT(0x03efa4a8, &destroyHkObject2Array<0x30u, 4u, 0x20u, 16u, 176u>);
BOTW_EXPORT(0x03efac9c, &destroyHkObject2Array<0x30u, 4u, 0x20u, 16u, 144u>);
BOTW_EXPORT(0x03f7ec98, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x03fb2d7c, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x03fc32c0, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x03fe04ec, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x040295b4, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x040ffa2c, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x04174210, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x041a5194, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x041bcc78, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x041c2b24, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x041c60d4, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x041ca258, &destroyHkObject2Array<0x18u, 4u, 0x0cu, 2u, 44u>);
BOTW_EXPORT(0x041cb404, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x041cc60c, &destroyHkObject2Array<0x14u, 4u, 0x08u, 1u, 32u>);
BOTW_EXPORT(0x041ccb24, &destroyHkObject2Array<0x14u, 4u, 0x08u, 4u, 32u>);
BOTW_EXPORT(0x041cd134, &destroyHkObject2Array<0x14u, 4u, 0x08u, 4u, 32u>);
BOTW_EXPORT(0x04209e08, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x0420a2dc, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x0420a60c, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x0420a96c, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x0420ae7c, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x0420b2ac, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x0420b630, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x0420b7d4, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x0420ba58, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x0420bbfc, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x04222f6c, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x042405dc, &destroyHkObject2Array<0x14u, 4u, 0x08u, 4u, 32u>);
BOTW_EXPORT(0x04243f64, &destroyHkObject2Array<0x14u, 4u, 0x08u, 4u, 32u>);
BOTW_EXPORT(0x0427a3c0, &destroyHkObject2Array<0x14u, 4u, 0x08u, 16u, 80u>);
BOTW_EXPORT(0x0428a7c4, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x042db544, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x0430960c, &destroyHkObject2Array<0x2cu, 4u, 0x20u, 16u, 64u>);
BOTW_EXPORT(0x0432b590, &destroyHkObject2Array<0x14u, 16u, 0x08u, 16u, 32u>);
BOTW_EXPORT(0x0433971c, &destroyHkObject2Array<0x28u, 4u, 0x1cu, 4u, 52u>);

BOTW_EXPORT(0x03e968c0, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x03ea8680, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x03ea875c, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x03eb0470, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x03ecec94, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x03edabb4, &destroyHkArray<4u, 16u>);
BOTW_EXPORT(0x03fc2cfc, &destroyHkArray<16u, 12u>);
BOTW_EXPORT(0x03fc3740, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x03fc9030, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x03fd1fb4, &destroyHkArray<16u, 12u>);
BOTW_EXPORT(0x03fec37c, &destroyHkArray<16u, 12u>);
BOTW_EXPORT(0x03fec86c, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x03fee234, &destroyHkArray<4u, 524u>);
BOTW_EXPORT(0x0400527c, &destroyHkArray<4u, 524u>);
BOTW_EXPORT(0x0400a788, &destroyHkArray<4u, 524u>);
BOTW_EXPORT(0x040293f4, &destroyHkArray<16u, 12u>);
BOTW_EXPORT(0x04029e90, &destroyHkArray<16u, 528u>);
BOTW_EXPORT(0x04046620, &destroyHkArray<16u, 12u>);
BOTW_EXPORT(0x0409a37c, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x0409aed4, &destroyHkArray<4u, 140u>);
BOTW_EXPORT(0x0409af9c, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x0409b054, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x0409b10c, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x0409b1c4, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x0409b27c, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x0409b334, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x0409b3ec, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x0409b4a4, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x0409b55c, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x0409b614, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x0409b6cc, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x0409b784, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x0409b83c, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x0409b8f4, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x0409b9ac, &destroyHkArray<4u, 12u>);
BOTW_EXPORT(0x040b8f90, &destroyHkArray<4u, 16u>);
BOTW_EXPORT(0x040ba248, &destroyHkArray<4u, 140u>);
BOTW_EXPORT(0x040ba300, &destroyHkArray<4u, 76u>);
BOTW_EXPORT(0x040ba63c, &destroyHkArray<4u, 76u>);
BOTW_EXPORT(0x040ba6f4, &destroyHkArray<4u, 76u>);
BOTW_EXPORT(0x040d8460, &destroyHkArray<4u, 268u>);
BOTW_EXPORT(0x040d872c, &destroyHkArray<4u, 268u>);
BOTW_EXPORT(0x040f7e60, &destroyHkArray<16u, 12u>);
BOTW_EXPORT(0x041b244c, &destroyHkArray<16u, 12u>);
BOTW_EXPORT(0x041bc98c, &destroyHkArray<16u, 12u>);
BOTW_EXPORT(0x042c3b30, &destroyHkArray<16u, 12u>);
BOTW_EXPORT(0x042c4d68, &destroyHkArray<4u, 268u>);
BOTW_EXPORT(0x042c4fa4, &destroyHkArray<4u, 24u>);
BOTW_EXPORT(0x042c5124, &destroyHkArray<16u, 1040u>);

BOTW_EXPORT(0x03ea9c64, &destroyHkArrayRouter<0x105baf50u, 32u, 12u>);
BOTW_EXPORT(0x03eef0bc, &destroyHkArrayRouter<0x105baf50u, 64u, 12u>);
BOTW_EXPORT(0x03ef6a04, &destroyHkArrayRouter<0x105baf50u, 32u, 12u>);
BOTW_EXPORT(0x03fcacf0, &destroyHkArrayRouter<0x105baf50u, 32u, 12u>);
BOTW_EXPORT(0x03fd463c, &destroyHkArrayRouter<0x105baf54u, 64u, 12u>);
BOTW_EXPORT(0x03feded4, &destroyHkArrayRouter<0x105baf54u, 32u, 12u>);
BOTW_EXPORT(0x03fee618, &destroyHkArrayRouter<0x105baf54u, 4u, 12u>);
BOTW_EXPORT(0x03ff0bbc, &destroyHkArrayRouter<0x105baf54u, 8u, 12u>);
BOTW_EXPORT(0x04029d40, &destroyHkArrayRouter<0x105baf54u, 8u, 268u>);
BOTW_EXPORT(0x04089c60, &destroyHkArrayRouter<0x105baf54u, 8u, 12u>);
BOTW_EXPORT(0x040a915c, &destroyHkArrayRouter<0x105baf54u, 32u, 12u>);
BOTW_EXPORT(0x040b8b20, &destroyHkArrayRouter<0x105baf54u, 8u, 12u>);
BOTW_EXPORT(0x040df280, &destroyHkArrayRouter<0x105baf50u, 8u, 12u>);
BOTW_EXPORT(0x0414f920, &destroyHkArrayRouter<0x105baf54u, 8u, 12u>);
BOTW_EXPORT(0x041b28ac, &destroyHkArrayRouter<0x105baf54u, 8u, 12u>);
BOTW_EXPORT(0x041e67b8, &destroyHkArrayRouter<0x105baf50u, 16u, 12u>);
BOTW_EXPORT(0x042c3d24, &destroyHkArrayRouter<0x105baf54u, 8u, 1036u>);
BOTW_EXPORT(0x042c4850, &destroyHkArrayRouter<0x105baf54u, 8u, 524u>);
BOTW_EXPORT(0x042c4ca8, &destroyHkArrayRouter<0x105baf54u, 16u, 2060u>);
BOTW_EXPORT(0x042c51dc, &destroyHkArrayRouter<0x105baf54u, 32u, 2064u>);
BOTW_EXPORT(0x042d74a0, &destroyHkArrayRouter<0x105baf50u, 16u, 12u>);
BOTW_EXPORT(0x042d7618, &destroyHkArrayRouter<0x105baf50u, 4u, 12u>);
BOTW_EXPORT(0x04318cb0, &destroyHkArrayRouter<0x105baf54u, 64u, 2060u>);
BOTW_EXPORT(0x04318d70, &destroyHkArrayRouter<0x105baf54u, 4u, 140u>);
BOTW_EXPORT(0x03e77d4c, &destroyHkObject1ArrayMasked<0x08u, 48u, 24u>);
BOTW_EXPORT(0x03efe154, &destroyHkObject1ArrayMasked<0x08u, 12u, 20u>);
BOTW_EXPORT(0x04002cb4, &destroyHkObject1ArrayMasked<0x0cu, 12u, 64u>);
BOTW_EXPORT(0x04002d90, &destroyHkObject1ArrayMasked<0x0cu, 12u, 64u>);
BOTW_EXPORT(0x04006854, &destroyHkObject1ArrayMasked<0x0cu, 12u, 64u>);
BOTW_EXPORT(0x04006930, &destroyHkObject1ArrayMasked<0x0cu, 12u, 64u>);
BOTW_EXPORT(0x04036a48, &destroyHkObject1ArrayMasked<0x0cu, 12u, 64u>);
BOTW_EXPORT(0x04036b24, &destroyHkObject1ArrayMasked<0x0cu, 12u, 64u>);
BOTW_EXPORT(0x0404eef4, &destroyHkObject1ArrayMasked<0x0cu, 12u, 64u>);
BOTW_EXPORT(0x04272c38, &destroyHkObject1ArrayMasked<0x08u, 12u, 20u>);
BOTW_EXPORT(0x04277168, &destroyHkObject1ArrayMasked<0x08u, 48u, 24u>);
BOTW_EXPORT(0x04278f98, &destroyHkObject1ArrayMasked<0x08u, 224u, 20u>);
BOTW_EXPORT(0x04279074, &destroyHkObject1ArrayMasked<0x08u, 80u, 20u>);
BOTW_EXPORT(0x042899ec, &destroyHkObject1ArrayMasked<0x08u, 48u, 24u>);
BOTW_EXPORT(0x04333c70, &destroyHkObject1ArrayMasked<0x08u, 48u, 20u>);
BOTW_EXPORT(0x04336a7c, &destroyHkObject1ArrayMasked<0x08u, 12u, 24u>);
BOTW_EXPORT(0x03ea853c, &destroyHkObjectVtbl<0x10u, 0x103f7cc8u, 32u>);
BOTW_EXPORT(0x03ea85c0, &destroyHkObjectVtbl<0x10u, 0x103f7cc8u, 48u>);
BOTW_EXPORT(0x03ee1140, &destroyHkObjectVtbl<0x10u, 0x103f92b8u, 32u>);
BOTW_EXPORT(0x03ee11c4, &destroyHkObjectVtbl<0x10u, 0x103f92b8u, 48u>);
BOTW_EXPORT(0x03ef668c, &destroyHkObjectVtbl<0x10u, 0x103fa1c4u, 32u>);
BOTW_EXPORT(0x03ef6710, &destroyHkObjectVtbl<0x10u, 0x103fa1c4u, 48u>);
BOTW_EXPORT(0x03efa140, &destroyHkObjectVtbl<0x10u, 0x103fa408u, 32u>);
BOTW_EXPORT(0x03efa1c4, &destroyHkObjectVtbl<0x10u, 0x103fa408u, 48u>);
BOTW_EXPORT(0x03f279f4, &destroyHkObjectVtbl<0x10u, 0x103fb040u, 32u>);
BOTW_EXPORT(0x03f27a78, &destroyHkObjectVtbl<0x10u, 0x103fb040u, 48u>);
BOTW_EXPORT(0x03f27bac, &destroyHkObjectVtbl<0x10u, 0x103fb248u, 32u>);
BOTW_EXPORT(0x03f27c30, &destroyHkObjectVtbl<0x10u, 0x103fb248u, 48u>);
BOTW_EXPORT(0x04042c70, &destroyHkObjectVtbl<0x10u, 0x10404fbcu, 24u>);
BOTW_EXPORT(0x040bad78, &destroyHkObjectVtbl<0x08u, 0x1040b4e0u, 12u>);
BOTW_EXPORT(0x040c1294, &destroyHkObjectVtbl<0x08u, 0x1040bad8u, 16u>);
BOTW_EXPORT(0x040c9490, &destroyHkObjectVtbl<0x08u, 0x1040c214u, 12u>);
BOTW_EXPORT(0x042f69a4, &destroyHkObjectVtbl<0x14u, 0x10443320u, 44u>);
BOTW_EXPORT(0x042fc6d4, &destroyHkObjectVtbl<0x08u, 0x10444420u, 12u>);
BOTW_EXPORT(0x03ce67ec, &destroyHkObjectSub<0x08u, 0x03f9c210u, 16u>);
BOTW_EXPORT(0x03ceb360, &destroyHkObjectSub<0x08u, 0x03f9c210u, 20u>);
BOTW_EXPORT(0x03cefcb8, &destroyHkObjectSub<0x08u, 0x03f9c210u, 56u>);
BOTW_EXPORT(0x03d66654, &destroyHkObjectSub<0x08u, 0x03f9c210u, 40u>);
BOTW_EXPORT(0x03f8e02c, &destroyHkObjectSub<0x08u, 0x03f9c210u, 12u>);
BOTW_EXPORT(0x041cde64, &destroyHkObjectSub<0x0cu, 0x03f9b178u, 28u>);
BOTW_EXPORT(0x041cdef0, &destroyHkObjectSub<0x0cu, 0x03f9b178u, 28u>);
BOTW_EXPORT(0x041ce000, &destroyHkObjectSub<0x08u, 0x03f9b178u, 32u>);
BOTW_EXPORT(0x041cfe80, &destroyHkObjectSub<0x08u, 0x03f9b178u, 32u>);
BOTW_EXPORT(0x0428d0e4, &destroyHkObjectSub<0x0cu, 0x03f9b178u, 28u>);
BOTW_EXPORT(0x0428d170, &destroyHkObjectSub<0x0cu, 0x03f9b178u, 28u>);
BOTW_EXPORT(0x0428f608, &destroyHkObjectSub<0x08u, 0x03f9c210u, 12u>);
BOTW_EXPORT(0x0428fdf4, &destroyHkObjectSub<0x08u, 0x03f9b178u, 32u>);
BOTW_EXPORT(0x042901e4, &destroyHkObjectSub<0x08u, 0x042904acu, 60u>);
BOTW_EXPORT(0x04310d10, &destroyHkObjectSub<0x14u, 0x03f9c210u, 24u>);
BOTW_EXPORT(0x04313274, &destroyHkObjectSub<0x14u, 0x03f9c210u, 24u>);
BOTW_EXPORT(0x04315660, &destroyHkObjectSub<0x14u, 0x03f9c210u, 24u>);
BOTW_EXPORT(0x04315858, &destroyHkObjectSub<0x14u, 0x03f9c210u, 28u>);
BOTW_EXPORT(0x04326b14, &destroyHkObjectSub<0x14u, 0x03f9c210u, 24u>);
BOTW_EXPORT(0x04327e0c, &destroyHkObjectSub<0x14u, 0x03f9c210u, 24u>);
BOTW_EXPORT(0x043298d4, &destroyHkObjectSub<0x14u, 0x03f9c210u, 24u>);
BOTW_EXPORT(0x04329f8c, &destroyHkObjectSub<0x14u, 0x03f9c210u, 24u>);
BOTW_EXPORT(0x0432aa1c, &destroyHkObjectSub<0x14u, 0x03f9c210u, 24u>);
BOTW_EXPORT(0x0432b9e4, &destroyHkObjectSub<0x14u, 0x03f9c210u, 24u>);
BOTW_EXPORT(0x04334448, &destroyHkObjectSub<0x14u, 0x03f9c210u, 24u>);
BOTW_EXPORT(0x043436c4, &destroyHkObjectSub<0x14u, 0x03f9c210u, 24u>);
BOTW_EXPORT(0x03ee0e3c, &destroyHkRefPair<0x08u, 0x0cu, 28u>);
BOTW_EXPORT(0x03ee0fac, &destroyHkRefPair<0x08u, 0x0cu, 28u>);
BOTW_EXPORT(0x03ef9c98, &destroyHkRefPair<0x08u, 0x0cu, 28u>);
BOTW_EXPORT(0x03ef9fc8, &destroyHkRefPair<0x08u, 0x0cu, 28u>);
BOTW_EXPORT(0x0427981c, &destroyHkRefPair<0x08u, 0x0cu, 28u>);
BOTW_EXPORT(0x0427998c, &destroyHkRefPair<0x08u, 0x0cu, 28u>);
BOTW_EXPORT(0x0431054c, &destroyHkRefPair<0x08u, 0x0cu, 28u>);
BOTW_EXPORT(0x043288d8, &destroyHkRefPair<0x08u, 0x0cu, 28u>);
BOTW_EXPORT(0x03e73844, &destroyHkRefSingle<0x08u, 16u>);
BOTW_EXPORT(0x03e97a08, &destroyHkRefSingle<0x0cu, 16u>);
BOTW_EXPORT(0x03edef68, &destroyHkRefSingle<0x18u, 64u>);
BOTW_EXPORT(0x03f93750, &destroyHkRefSingle<0x08u, 16u>);
BOTW_EXPORT(0x03f94a9c, &destroyHkRefSingle<0x08u, 12u>);
BOTW_EXPORT(0x04063e38, &destroyHkRefSingle<0x0cu, 16u>);
BOTW_EXPORT(0x04067f40, &destroyHkRefSingle<0x0cu, 48u>);
BOTW_EXPORT(0x040c1318, &destroyHkRefSingle<0x0cu, 48u>);
BOTW_EXPORT(0x0427a1c4, &destroyHkRefSingle<0x08u, 64u>);
BOTW_EXPORT(0x04290d54, &destroyHkRefSingle<0x08u, 12u>);
BOTW_EXPORT(0x0429c5d4, &destroyHkRefSingle<0x08u, 12u>);
BOTW_EXPORT(0x042a8b60, &destroyHkRefSingle<0x08u, 12u>);
BOTW_EXPORT(0x042a8d88, &destroyHkRefSingle<0x08u, 12u>);
BOTW_EXPORT(0x04338cc8, &destroyHkRefSingle<0x50u, 84u>);
BOTW_EXPORT(0x03ea9d24, &destroyHkArrayMaskedRouter<0x105baf50u, 48u, 12u>);
BOTW_EXPORT(0x03eb013c, &destroyHkArrayMaskedRouter<0x105baf50u, 40u, 12u>);
BOTW_EXPORT(0x03eb42c8, &destroyHkArrayMaskedRouter<0x105baf50u, 40u, 12u>);
BOTW_EXPORT(0x03eef714, &destroyHkArrayMaskedRouter<0x105baf54u, 80u, 12u>);
BOTW_EXPORT(0x03efb87c, &destroyHkArrayMaskedRouter<0x105baf54u, 12u, 12u>);
BOTW_EXPORT(0x03fc8e34, &destroyHkArrayMaskedRouter<0x105baf54u, 12u, 12u>);
BOTW_EXPORT(0x040297b0, &destroyHkArrayMaskedRouter<0x105baf50u, 12u, 12u>);
BOTW_EXPORT(0x040c72ec, &destroyHkArrayMaskedRouter<0x105baf54u, 28u, 12u>);
BOTW_EXPORT(0x040c73b0, &destroyHkArrayMaskedRouter<0x105baf54u, 12u, 12u>);
BOTW_EXPORT(0x040d865c, &destroyHkArrayMaskedRouter<0x105baf54u, 12u, 780u>);
BOTW_EXPORT(0x040d8a70, &destroyHkArrayMaskedRouter<0x105baf54u, 12u, 396u>);
BOTW_EXPORT(0x0415f638, &destroyHkArrayMaskedRouter<0x105baf54u, 144u, 304u>);
BOTW_EXPORT(0x041c2980, &destroyHkArrayMaskedRouter<0x105baf54u, 144u, 448u>);
BOTW_EXPORT(0x041c2c3c, &destroyHkArrayMaskedRouter<0x105baf54u, 144u, 160u>);
BOTW_EXPORT(0x041ebd14, &destroyHkArrayMaskedRouter<0x105baf50u, 12u, 12u>);
BOTW_EXPORT(0x042c4bc8, &destroyHkArrayMaskedRouter<0x105baf54u, 20u, 332u>);
BOTW_EXPORT(0x042c4e20, &destroyHkArrayMaskedRouter<0x105baf54u, 20u, 32u>);
BOTW_EXPORT(0x04038568, &destroyHkObject1Array<0x0cu, 8u, 56u>);
BOTW_EXPORT(0x0403863c, &destroyHkObject1Array<0x0cu, 8u, 56u>);
BOTW_EXPORT(0x04044adc, &destroyHkObject1Array<0x0cu, 8u, 56u>);
BOTW_EXPORT(0x04174440, &destroyHkObject1Array<0x08u, 8u, 20u>);
BOTW_EXPORT(0x04194fc0, &destroyHkObject1Array<0x08u, 8u, 20u>);
BOTW_EXPORT(0x041a80f0, &destroyHkObject1Array<0x08u, 4u, 20u>);
BOTW_EXPORT(0x041bd104, &destroyHkObject1Array<0x08u, 8u, 20u>);
BOTW_EXPORT(0x041c6b9c, &destroyHkObject1Array<0x08u, 64u, 24u>);
BOTW_EXPORT(0x0428faa8, &destroyHkObject1Array<0x10u, 32u, 28u>);
BOTW_EXPORT(0x042fb718, &destroyHkObject1Array<0x10u, 32u, 32u>);
BOTW_EXPORT(0x04332c78, &destroyHkObject1Array<0x10u, 32u, 28u>);
BOTW_EXPORT(0x04335c18, &destroyHkObject1Array<0x10u, 32u, 28u>);
BOTW_EXPORT(0x03d4002c, &destroyHkObject2ArraySub<0x78u, 256u, 0x6cu, 256u, 0x03e2ba94u, 132u>);
BOTW_EXPORT(0x03d628bc, &destroyHkObject2ArraySub<0x74u, 256u, 0x68u, 256u, 0x03e2a1b4u, 128u>);
BOTW_EXPORT(0x03d6989c, &destroyHkObject2ArraySub<0xb8u, 512u, 0xacu, 256u, 0x03e2f414u, 196u>);
BOTW_EXPORT(0x03d7bacc, &destroyHkObject2ArraySub<0xb8u, 1024u, 0xacu, 512u, 0x03e2f414u, 196u>);
BOTW_EXPORT(0x03dbf898, &destroyHkObject2ArraySub<0xb8u, 256u, 0xacu, 128u, 0x03e2f414u, 196u>);
BOTW_EXPORT(0x03dc9c3c, &destroyHkObject2ArraySub<0xb0u, 512u, 0xa4u, 256u, 0x03e2b70cu, 188u>);
BOTW_EXPORT(0x03ddbf48, &destroyHkObject2ArraySub<0xb0u, 1024u, 0xa4u, 512u, 0x03e2b70cu, 188u>);
BOTW_EXPORT(0x03e1fe08, &destroyHkObject2ArraySub<0xb0u, 256u, 0xa4u, 128u, 0x03e2b70cu, 188u>);
BOTW_EXPORT(0x040c2764, &destroyHkObject2ArraySub<0xa4u, 8u, 0x6cu, 8u, 0x040d0040u, 384u>);
BOTW_EXPORT(0x04238228, &destroyHkObject2ArraySub<0x1cu, 16u, 0x10u, 256u, 0x03cf0f34u, 40u>);
BOTW_EXPORT(0x03e8abcc, &destroyHkObject2ArrayMasked<0x14u, 48u, 0x08u, 4u, 48u>);
BOTW_EXPORT(0x03edae50, &destroyHkObject2ArrayMasked<0x14u, 48u, 0x08u, 4u, 48u>);
BOTW_EXPORT(0x03ee0bec, &destroyHkObject2ArrayMasked<0x14u, 48u, 0x08u, 4u, 48u>);
BOTW_EXPORT(0x03ee0d14, &destroyHkObject2ArrayMasked<0x14u, 48u, 0x08u, 4u, 48u>);
BOTW_EXPORT(0x03ef1394, &destroyHkObject2ArrayMasked<0x14u, 48u, 0x08u, 4u, 48u>);
BOTW_EXPORT(0x03efab74, &destroyHkObject2ArrayMasked<0x14u, 48u, 0x08u, 4u, 48u>);
BOTW_EXPORT(0x03efb308, &destroyHkObject2ArrayMasked<0x14u, 48u, 0x08u, 4u, 48u>);
BOTW_EXPORT(0x040226f0, &destroyHkObjectVtblRef<0x14u, 0x10405208u, 0x18u, 32u>);
BOTW_EXPORT(0x040245ac, &destroyHkObjectVtblRef<0x14u, 0x10405208u, 0x18u, 32u>);
BOTW_EXPORT(0x040246bc, &destroyHkObjectVtblRef<0x14u, 0x10405208u, 0x18u, 96u>);
BOTW_EXPORT(0x0402510c, &destroyHkObjectVtblRef<0x14u, 0x10405208u, 0x18u, 32u>);
BOTW_EXPORT(0x0402521c, &destroyHkObjectVtblRef<0x14u, 0x10405208u, 0x18u, 48u>);
BOTW_EXPORT(0x04051114, &destroyHkObjectVtblRef<0x10u, 0x10405208u, 0x14u, 112u>);
BOTW_EXPORT(0x042f1594, &destroyHkObjectVtblRef<0x14u, 0x10405208u, 0x18u, 48u>);
BOTW_EXPORT(0x03ceaa8c, &destroyHkObject1ArraySub<0x0cu, 16u, 0x08u, 0x03f9c210u, 24u>);
BOTW_EXPORT(0x03d675f8, &destroyHkObject1ArraySub<0x10u, 2u, 0x08u, 0x03f9c210u, 40u>);
BOTW_EXPORT(0x03e343e8, &destroyHkObject1ArraySub<0x1cu, 4u, 0x08u, 0x03f9c210u, 44u>);
BOTW_EXPORT(0x03e5e218, &destroyHkObject1ArraySub<0x0cu, 16u, 0x08u, 0x03f9c210u, 24u>);
BOTW_EXPORT(0x04227e68, &destroyHkObject1ArraySub<0x38u, 2u, 0x08u, 0x03f9c210u, 72u>);
BOTW_EXPORT(0x04236b98, &destroyHkObject1ArraySub<0x38u, 2u, 0x08u, 0x03f9c210u, 72u>);
BOTW_EXPORT(0x04340d90, &destroyHkObject1ArraySub<0x0cu, 1u, 0x08u, 0x03f9c210u, 32u>);
BOTW_EXPORT(0x04342f28, &destroyHkObject1ArraySub<0x10u, 1u, 0x08u, 0x03f9c210u, 28u>);
BOTW_EXPORT(0x0405de5c, &destroyHkObjectVtblRef<0x00u, 0x10406ee4u, 0xb8u, 288u>);
BOTW_EXPORT(0x0405fc50, &destroyHkObjectVtblRef<0x00u, 0x10407074u, 0xa8u, 272u>);
BOTW_EXPORT(0x04064a1c, &destroyHkObjectVtblRef<0x00u, 0x104077e0u, 0x20u, 176u>);
BOTW_EXPORT(0x04077470, &destroyHkObjectVtblRef<0x00u, 0x10409198u, 0x118u, 288u>);
BOTW_EXPORT(0x0430598c, &destroyHkObjectVtblRef<0x00u, 0x1044818cu, 0xa8u, 304u>);
