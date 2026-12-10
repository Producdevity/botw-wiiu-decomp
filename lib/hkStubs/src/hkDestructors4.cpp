// Verified against Wii U v208.
#include "hkDestructorBase.h"

namespace {

template <u32 RouterPtrAddr>
[[maybe_unused]] inline void clearHkArrayFieldRouter(u8* field_addr, u32 elem_size, bool mask_cap) {
    auto* arr = reinterpret_cast<hk::HkArrayBase*>(field_addr);
    if (arr != nullptr) {
        arr->mSize = 0;
        const u32 cap = arr->mCapacityAndFlags;
        if ((cap & 0x80000000u) == 0u) {
#if BOTW_GUEST_LAYOUT
            auto* router_slot = botw::guest_to_host<be<u32>>(RouterPtrAddr);
            const u32 router = *router_slot;
            const u32 vtbl = *botw::guest_to_host<be<u32>>(router);
            const u32 free_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x2cu);
            const u32 count = mask_cap ? (cap & 0x3fffffffu) : cap;
            botw::abi::call<void>(free_fn, RouterPtrAddr, arr->mData.raw(), count * elem_size);
#else
            (void)elem_size;
            (void)mask_cap;
#endif
        }
        arr->mData = nullptr;
        arr->mCapacityAndFlags = 0x80000000u;
    }
}

[[maybe_unused]] inline void freeHkFixedObject(u8* self, u32 flags, u32 obj_size) {
    if ((flags & 1u) == 0u)
        return;
#if BOTW_GUEST_LAYOUT
    const u32 tls = botw::abi::call<u32>(hk::kTlsGetAddr, hk::kTlsKeyAddr);
    const u32 tls_obj = *botw::guest_to_host<be<u32>>(tls);
    const u32 heap = *botw::guest_to_host<be<u32>>(tls_obj + 0x2cu);
    const u32 heap_vtbl = *botw::guest_to_host<be<u32>>(heap);
    const u32 free_fn = *botw::guest_to_host<be<u32>>(heap_vtbl + 0x1cu);
    botw::abi::call<void>(free_fn, heap, self, obj_size);
#else
    (void)self;
    (void)obj_size;
#endif
}

template <bool ZeroField, bool NullCheck>
[[maybe_unused]] inline void releaseHkRefOpt(u8* field_addr) {
    if (field_addr == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    const u32 ptr = *reinterpret_cast<const be<u32>*>(field_addr);
    if (!NullCheck || ptr != 0u) {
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
    if constexpr (ZeroField)
        *reinterpret_cast<be<u32>*>(field_addr) = 0u;
#endif
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 Off2, u32 Fn2, u32 Arg2, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_0(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    hk::callHkSubDtor(self + Off2, Fn2, Arg2);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 Off2, u32 Elem2, bool Mask2, u32 Router2, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_1(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_2(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, bool NullChk1, u32 Off2, u32 Fn2, u32 Arg2,
          u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_3(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1, NullChk1>(self + Off1);
    hk::callHkSubDtor(self + Off2, Fn2, Arg2);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 FallbackSize> [[maybe_unused]] void destroyHkPatternV2_4(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    freeHkFixedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, bool NullChk1, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_5(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1, NullChk1>(self + Off1);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 Off2, u32 Elem2, bool Mask2, u32 Router2, u32 Off3, u32 Elem3,
          bool Mask3, u32 Router3, u32 Off4, u32 Fn4, u32 Arg4, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_6(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    clearHkArrayFieldRouter<Router3>(self + Off3, Elem3, Mask3);
    hk::callHkSubDtor(self + Off4, Fn4, Arg4);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_7(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    freeHkFixedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, bool Zero1, bool NullChk1,
          u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_8(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    releaseHkRefOpt<Zero1, NullChk1>(self + Off1);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, bool Zero0, bool NullChk0, u32 Off1, u32 Elem1, bool Mask1, u32 Router1,
          u32 Off2, u32 Elem2, bool Mask2, u32 Router2, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_9(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    releaseHkRefOpt<Zero0, NullChk0>(self + Off0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, bool NullChk1, u32 Off2, u32 Vtbl2, u32 Off3,
          bool Zero3, bool NullChk3, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_10(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1, NullChk1>(self + Off1);
    hk::writeHkVtbl(self, Off2, Vtbl2);
    releaseHkRefOpt<Zero3, NullChk3>(self + Off3);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Elem1, bool Mask1, u32 Router1, u32 Off2, u32 Elem2,
          bool Mask2, u32 Router2, u32 Off3, u32 Vtbl3, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_11(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    hk::writeHkVtbl(self, Off3, Vtbl3);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 Off2, u32 Elem2, bool Mask2, u32 Router2, u32 Off3, u32 Elem3,
          bool Mask3, u32 Router3, u32 Off4, u32 Elem4, bool Mask4, u32 Router4, u32 Off5,
          u32 Elem5, bool Mask5, u32 Router5, u32 Off6, u32 Fn6, u32 Arg6, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_12(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    clearHkArrayFieldRouter<Router3>(self + Off3, Elem3, Mask3);
    clearHkArrayFieldRouter<Router4>(self + Off4, Elem4, Mask4);
    clearHkArrayFieldRouter<Router5>(self + Off5, Elem5, Mask5);
    hk::callHkSubDtor(self + Off6, Fn6, Arg6);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 Off2, u32 Elem2, bool Mask2, u32 Router2, u32 Off3, u32 Elem3,
          bool Mask3, u32 Router3, u32 Off4, u32 Elem4, bool Mask4, u32 Router4, u32 Off5,
          u32 Elem5, bool Mask5, u32 Router5, u32 Off6, u32 Elem6, bool Mask6, u32 Router6,
          u32 Off7, u32 Elem7, bool Mask7, u32 Router7, u32 Off8, u32 Elem8, bool Mask8,
          u32 Router8, u32 Off9, u32 Fn9, u32 Arg9, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_13(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    clearHkArrayFieldRouter<Router3>(self + Off3, Elem3, Mask3);
    clearHkArrayFieldRouter<Router4>(self + Off4, Elem4, Mask4);
    clearHkArrayFieldRouter<Router5>(self + Off5, Elem5, Mask5);
    clearHkArrayFieldRouter<Router6>(self + Off6, Elem6, Mask6);
    clearHkArrayFieldRouter<Router7>(self + Off7, Elem7, Mask7);
    clearHkArrayFieldRouter<Router8>(self + Off8, Elem8, Mask8);
    hk::callHkSubDtor(self + Off9, Fn9, Arg9);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 Off2, u32 Elem2, bool Mask2, u32 Router2, u32 Off3, u32 Fn3, u32 Arg3,
          u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_14(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    hk::callHkSubDtor(self + Off3, Fn3, Arg3);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 Off2, u32 Elem2, bool Mask2, u32 Router2, u32 Off3, u32 Elem3,
          bool Mask3, u32 Router3, u32 Off4, u32 Elem4, bool Mask4, u32 Router4, u32 Off5,
          u32 Elem5, bool Mask5, u32 Router5, u32 Off6, bool Zero6, bool NullChk6, u32 Off7,
          bool Zero7, bool NullChk7, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_15(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    clearHkArrayFieldRouter<Router3>(self + Off3, Elem3, Mask3);
    clearHkArrayFieldRouter<Router4>(self + Off4, Elem4, Mask4);
    clearHkArrayFieldRouter<Router5>(self + Off5, Elem5, Mask5);
    releaseHkRefOpt<Zero6, NullChk6>(self + Off6);
    releaseHkRefOpt<Zero7, NullChk7>(self + Off7);
    freeHkFixedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 Off2, u32 Elem2, bool Mask2, u32 Router2, u32 Off3, bool Zero3,
          bool NullChk3, u32 Off4, u32 Fn4, u32 Arg4, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_16(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    releaseHkRefOpt<Zero3, NullChk3>(self + Off3);
    hk::callHkSubDtor(self + Off4, Fn4, Arg4);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 Off2, u32 Elem2, bool Mask2, u32 Router2, u32 Off3, u32 Elem3,
          bool Mask3, u32 Router3, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_17(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    clearHkArrayFieldRouter<Router3>(self + Off3, Elem3, Mask3);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, u32 Elem1, bool Mask1, u32 Router1, u32 Off2,
          u32 Elem2, bool Mask2, u32 Router2, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_18(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::callHkSubDtor(self + Off0, Fn0, Arg0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    freeHkFixedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 Off2, u32 Elem2, bool Mask2, u32 Router2, u32 Off3, bool Zero3,
          bool NullChk3, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_19(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    releaseHkRefOpt<Zero3, NullChk3>(self + Off3);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, bool Zero0, bool NullChk0, u32 Off1, u32 Elem1, bool Mask1, u32 Router1,
          u32 Off2, u32 Elem2, bool Mask2, u32 Router2, u32 Off3, u32 Elem3, bool Mask3,
          u32 Router3, u32 Off4, u32 Elem4, bool Mask4, u32 Router4, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_20(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    releaseHkRefOpt<Zero0, NullChk0>(self + Off0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    clearHkArrayFieldRouter<Router3>(self + Off3, Elem3, Mask3);
    clearHkArrayFieldRouter<Router4>(self + Off4, Elem4, Mask4);
    freeHkFixedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1, u32 Arg1, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_21(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    hk::callHkSubDtor(self + Off1, Fn1, Arg1);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, bool NullChk1, u32 Off2, u32 Elem2, bool Mask2,
          u32 Router2, u32 Off3, u32 Elem3, bool Mask3, u32 Router3, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_22(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1, NullChk1>(self + Off1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    clearHkArrayFieldRouter<Router3>(self + Off3, Elem3, Mask3);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Elem1, bool Mask1, u32 Router1, u32 Off2, u32 Elem2,
          bool Mask2, u32 Router2, u32 Off3, u32 Elem3, bool Mask3, u32 Router3, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_23(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    clearHkArrayFieldRouter<Router3>(self + Off3, Elem3, Mask3);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, bool NullChk1, u32 Off2, u32 Elem2, bool Mask2,
          u32 Router2, u32 Off3, u32 Fn3, u32 Arg3, u32 Off4, u32 Elem4, bool Mask4, u32 Router4,
          u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_24(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1, NullChk1>(self + Off1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    hk::callHkSubDtor(self + Off3, Fn3, Arg3);
    clearHkArrayFieldRouter<Router4>(self + Off4, Elem4, Mask4);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 Off2, u32 Elem2, bool Mask2, u32 Router2, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_25(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    freeHkFixedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, u32 Elem2, bool Mask2, u32 Router2,
          u32 Off3, u32 Elem3, bool Mask3, u32 Router3, u32 Off4, u32 Elem4, bool Mask4,
          u32 Router4, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_26(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    hk::writeHkVtbl(self, Off1, Vtbl1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    clearHkArrayFieldRouter<Router3>(self + Off3, Elem3, Mask3);
    clearHkArrayFieldRouter<Router4>(self + Off4, Elem4, Mask4);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, u32 Vtbl2, u32 Off3, u32 Fn3,
          u32 Arg3, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_27(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    hk::writeHkVtbl(self, Off1, Vtbl1);
    hk::writeHkVtbl(self, Off2, Vtbl2);
    hk::callHkSubDtor(self + Off3, Fn3, Arg3);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, bool NullChk1, u32 Off2, bool Zero2,
          bool NullChk2, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_28(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1, NullChk1>(self + Off1);
    releaseHkRefOpt<Zero2, NullChk2>(self + Off2);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 Off2, u32 Elem2, bool Mask2, u32 Router2, u32 Off3, u32 Elem3,
          bool Mask3, u32 Router3, u32 Off4, u32 Elem4, bool Mask4, u32 Router4, u32 Off5, u32 Fn5,
          u32 Arg5, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_29(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    clearHkArrayFieldRouter<Router3>(self + Off3, Elem3, Mask3);
    clearHkArrayFieldRouter<Router4>(self + Off4, Elem4, Mask4);
    hk::callHkSubDtor(self + Off5, Fn5, Arg5);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 Off2, u32 Elem2, bool Mask2, u32 Router2, u32 Off3, u32 Elem3,
          bool Mask3, u32 Router3, u32 Off4, u32 Elem4, bool Mask4, u32 Router4, u32 Off5,
          u32 Elem5, bool Mask5, u32 Router5, u32 Off6, u32 Elem6, bool Mask6, u32 Router6,
          u32 Off7, u32 Elem7, bool Mask7, u32 Router7, u32 Off8, u32 Elem8, bool Mask8,
          u32 Router8, u32 Off9, u32 Elem9, bool Mask9, u32 Router9, u32 Off10, u32 Elem10,
          bool Mask10, u32 Router10, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_30(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    clearHkArrayFieldRouter<Router3>(self + Off3, Elem3, Mask3);
    clearHkArrayFieldRouter<Router4>(self + Off4, Elem4, Mask4);
    clearHkArrayFieldRouter<Router5>(self + Off5, Elem5, Mask5);
    clearHkArrayFieldRouter<Router6>(self + Off6, Elem6, Mask6);
    clearHkArrayFieldRouter<Router7>(self + Off7, Elem7, Mask7);
    clearHkArrayFieldRouter<Router8>(self + Off8, Elem8, Mask8);
    clearHkArrayFieldRouter<Router9>(self + Off9, Elem9, Mask9);
    clearHkArrayFieldRouter<Router10>(self + Off10, Elem10, Mask10);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 Off2, bool Zero2, bool NullChk2, u32 Off3, bool Zero3, bool NullChk3,
          u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_31(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    releaseHkRefOpt<Zero2, NullChk2>(self + Off2);
    releaseHkRefOpt<Zero3, NullChk3>(self + Off3);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Elem1, bool Mask1,
          u32 Router1, u32 Off2, u32 Elem2, bool Mask2, u32 Router2, u32 Off3, u32 Elem3,
          bool Mask3, u32 Router3, u32 Off4, u32 Elem4, bool Mask4, u32 Router4, u32 Off5,
          u32 Elem5, bool Mask5, u32 Router5, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_32(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    clearHkArrayFieldRouter<Router3>(self + Off3, Elem3, Mask3);
    clearHkArrayFieldRouter<Router4>(self + Off4, Elem4, Mask4);
    clearHkArrayFieldRouter<Router5>(self + Off5, Elem5, Mask5);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, bool Zero2, bool NullChk2, u32 Off3,
          u32 Vtbl3, u32 Off4, u32 Elem4, bool Mask4, u32 Router4, u32 Off5, u32 Vtbl5, u32 Off6,
          u32 Vtbl6, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_33(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    hk::writeHkVtbl(self, Off1, Vtbl1);
    releaseHkRefOpt<Zero2, NullChk2>(self + Off2);
    hk::writeHkVtbl(self, Off3, Vtbl3);
    clearHkArrayFieldRouter<Router4>(self + Off4, Elem4, Mask4);
    hk::writeHkVtbl(self, Off5, Vtbl5);
    hk::writeHkVtbl(self, Off6, Vtbl6);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_34(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    freeHkFixedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Fn1, u32 Arg1,
          u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_35(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    hk::callHkSubDtor(self + Off1, Fn1, Arg1);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, bool Zero2, bool NullChk2, u32 Off3,
          bool Zero3, bool NullChk3, u32 Off4, u32 Vtbl4, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_36(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    hk::writeHkVtbl(self, Off1, Vtbl1);
    releaseHkRefOpt<Zero2, NullChk2>(self + Off2);
    releaseHkRefOpt<Zero3, NullChk3>(self + Off3);
    hk::writeHkVtbl(self, Off4, Vtbl4);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Elem1, bool Mask1, u32 Router1, u32 Off2, u32 Elem2,
          bool Mask2, u32 Router2, u32 Off3, u32 Elem3, bool Mask3, u32 Router3, u32 Off4,
          u32 Vtbl4, u32 FallbackSize>
[[maybe_unused]] void destroyHkPatternV2_37(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    clearHkArrayFieldRouter<Router3>(self + Off3, Elem3, Mask3);
    hk::writeHkVtbl(self, Off4, Vtbl4);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

} // namespace

BOTW_EXPORT(0x03d37474, &destroyHkPatternV2_0<0x78u, 768u, true, 0x105baf54u, 0x6cu, 512u, false,
                                              0x105baf54u, 0x00u, 0x03e2ba94u, 0u, 132u>);
BOTW_EXPORT(0x03d58408, &destroyHkPatternV2_0<0x74u, 768u, true, 0x105baf54u, 0x68u, 512u, false,
                                              0x105baf54u, 0x00u, 0x03e2a1b4u, 0u, 128u>);
BOTW_EXPORT(0x03da3904, &destroyHkPatternV2_0<0xb8u, 768u, true, 0x105baf54u, 0xacu, 384u, true,
                                              0x105baf54u, 0x00u, 0x03e2f414u, 0u, 196u>);
BOTW_EXPORT(0x03e03ea8, &destroyHkPatternV2_0<0xb0u, 768u, true, 0x105baf54u, 0xa4u, 384u, true,
                                              0x105baf54u, 0x00u, 0x03e2b70cu, 0u, 188u>);
BOTW_EXPORT(0x03e2d3ec, &destroyHkPatternV2_0<0x24u, 2u, true, 0x105baf54u, 0x18u, 80u, true,
                                              0x105baf54u, 0x08u, 0x03f9c210u, 2u, 48u>);
BOTW_EXPORT(0x03e3095c, &destroyHkPatternV2_0<0x24u, 64u, false, 0x105baf54u, 0x18u, 4u, false,
                                              0x105baf54u, 0x08u, 0x03f9c210u, 2u, 48u>);
BOTW_EXPORT(0x0422e024, &destroyHkPatternV2_0<0x1cu, 28u, true, 0x105baf54u, 0x10u, 448u, true,
                                              0x105baf54u, 0x00u, 0x03cf0f34u, 0u, 40u>);
BOTW_EXPORT(0x0422f890, &destroyHkPatternV2_0<0x1cu, 48u, true, 0x105baf54u, 0x10u, 768u, true,
                                              0x105baf54u, 0x00u, 0x03cf0f34u, 0u, 44u>);
BOTW_EXPORT(0x042329f4, &destroyHkPatternV2_0<0x1cu, 20u, true, 0x105baf54u, 0x10u, 320u, true,
                                              0x105baf54u, 0x00u, 0x03cf0f34u, 0u, 40u>);
BOTW_EXPORT(0x0423a994, &destroyHkPatternV2_0<0x1cu, 32u, false, 0x105baf54u, 0x10u, 32u, false,
                                              0x105baf54u, 0x00u, 0x03cf0f34u, 0u, 40u>);
BOTW_EXPORT(0x03e36e1c, &destroyHkPatternV2_1<0x20u, 1u, true, 0x105baf54u, 0x14u, 4u, true,
                                              0x105baf54u, 0x08u, 4u, false, 0x105baf54u, 48u>);
BOTW_EXPORT(0x03e70924, &destroyHkPatternV2_1<0x20u, 16u, false, 0x105baf54u, 0x14u, 12u, true,
                                              0x105baf54u, 0x08u, 16u, true, 0x105baf54u, 56u>);
BOTW_EXPORT(0x03edccf0, &destroyHkPatternV2_1<0x28u, 16u, false, 0x105baf54u, 0x1cu, 16u, false,
                                              0x105baf54u, 0x08u, 16u, false, 0x105baf54u, 96u>);
BOTW_EXPORT(0x03ee1360, &destroyHkPatternV2_1<0x28u, 4u, false, 0x105baf54u, 0x1cu, 16u, false,
                                              0x105baf54u, 0x10u, 16u, false, 0x105baf54u, 56u>);
BOTW_EXPORT(0x03ee17e4, &destroyHkPatternV2_1<0x28u, 4u, false, 0x105baf54u, 0x1cu, 16u, false,
                                              0x105baf54u, 0x10u, 16u, false, 0x105baf54u, 56u>);
BOTW_EXPORT(0x0421ee08, &destroyHkPatternV2_1<0x24u, 64u, false, 0x105baf54u, 0x18u, 64u, true,
                                              0x105baf54u, 0x0cu, 2u, true, 0x105baf54u, 256u>);
BOTW_EXPORT(0x0424553c, &destroyHkPatternV2_1<0x4cu, 4u, false, 0x105baf54u, 0x40u, 4u, false,
                                              0x105baf54u, 0x34u, 16u, false, 0x105baf54u, 96u>);
BOTW_EXPORT(0x0424ff50, &destroyHkPatternV2_1<0x20u, 16u, false, 0x105baf54u, 0x14u, 12u, true,
                                              0x105baf54u, 0x08u, 16u, true, 0x105baf54u, 56u>);
BOTW_EXPORT(0x042ecf84, &destroyHkPatternV2_1<0x20u, 2u, true, 0x105baf54u, 0x14u, 12u, true,
                                              0x105baf54u, 0x08u, 12u, true, 0x105baf54u, 44u>);
BOTW_EXPORT(0x0431b39c, &destroyHkPatternV2_1<0x20u, 4u, false, 0x105baf54u, 0x14u, 4u, false,
                                              0x105baf54u, 0x08u, 4u, false, 0x105baf54u, 44u>);
BOTW_EXPORT(
    0x03e840c0,
    &destroyHkPatternV2_2<0x14u, 4u, false, 0x105baf54u, 0x08u, 144u, true, 0x105baf54u, 48u>);
BOTW_EXPORT(
    0x03e8af54,
    &destroyHkPatternV2_2<0x44u, 16u, false, 0x105baf54u, 0x38u, 16u, false, 0x105baf54u, 80u>);
BOTW_EXPORT(0x04059d34,
            &destroyHkPatternV2_2<0x14u, 1u, true, 0x105baf54u, 0x08u, 2u, true, 0x105baf54u, 32u>);
BOTW_EXPORT(
    0x04289cb8,
    &destroyHkPatternV2_2<0x5cu, 32u, false, 0x105baf54u, 0x50u, 32u, false, 0x105baf54u, 144u>);
BOTW_EXPORT(
    0x042917f4,
    &destroyHkPatternV2_2<0x14u, 32u, false, 0x105baf54u, 0x08u, 40u, true, 0x105baf54u, 36u>);
BOTW_EXPORT(
    0x042a8c58,
    &destroyHkPatternV2_2<0x14u, 32u, false, 0x105baf54u, 0x08u, 40u, true, 0x105baf54u, 36u>);
BOTW_EXPORT(
    0x043144c4,
    &destroyHkPatternV2_2<0x14u, 4u, false, 0x105baf54u, 0x08u, 4u, false, 0x105baf54u, 32u>);
BOTW_EXPORT(
    0x04335cec,
    &destroyHkPatternV2_2<0x98u, 1u, true, 0x105baf54u, 0x8cu, 40u, true, 0x105baf54u, 208u>);
BOTW_EXPORT(
    0x04339158,
    &destroyHkPatternV2_2<0x14u, 12u, true, 0x105baf54u, 0x08u, 48u, true, 0x105baf54u, 32u>);
BOTW_EXPORT(
    0x03ce7558,
    &destroyHkPatternV2_3<0x00u, 0x103ee1d4u, 0xf0u, false, false, 0x00u, 0x03cefb44u, 0u, 256u>);
BOTW_EXPORT(
    0x03ce78e8,
    &destroyHkPatternV2_3<0x00u, 0x103ee258u, 0xf0u, false, false, 0x00u, 0x03cefb44u, 0u, 256u>);
BOTW_EXPORT(0x03e5b44c, &destroyHkPatternV2_4<12u>);
BOTW_EXPORT(0x03f8e2d0, &destroyHkPatternV2_4<12u>);
BOTW_EXPORT(0x03f99d8c, &destroyHkPatternV2_4<4u>);
BOTW_EXPORT(0x03fa37d8, &destroyHkPatternV2_4<80u>);
BOTW_EXPORT(0x04159804, &destroyHkPatternV2_5<0x00u, 0x1040de64u, 0x0cu, false, false, 80u>);
BOTW_EXPORT(0x042fb07c, &destroyHkPatternV2_5<0x00u, 0x10443ee8u, 0x14u, false, false, 48u>);
BOTW_EXPORT(0x03cf6768, &destroyHkPatternV2_6<0x34u, 2u, true, 0x105baf54u, 0x28u, 64u, true,
                                              0x105baf54u, 0x1cu, 2u, true, 0x105baf54u, 0x10u, 2u,
                                              true, 0x105baf54u, 0x08u, 0x03f9c210u, 2u, 88u>);
BOTW_EXPORT(0x0423bfa4,
            &destroyHkPatternV2_6<0x34u, 32u, false, 0x105baf54u, 0x28u, 352u, true, 0x105baf54u,
                                  0x1cu, 32u, false, 0x105baf54u, 0x10u, 352u, true, 0x105baf54u,
                                  0x00u, 0x03cf0f34u, 0u, 64u>);
BOTW_EXPORT(0x03edaa38,
            &destroyHkPatternV2_7<0x1cu, 1u, true, 0x105baf50u, 0x10u, 1u, true, 0x105baf50u, 40u>);
BOTW_EXPORT(0x03efa39c,
            &destroyHkPatternV2_7<0x1cu, 1u, true, 0x105baf50u, 0x10u, 1u, true, 0x105baf50u, 40u>);
BOTW_EXPORT(0x03f6e57c, &destroyHkPatternV2_9<0x74u, true, true, 0x5cu, 32u, false, 0x105baf54u,
                                              0x50u, 32u, false, 0x105baf54u, 128u>);
BOTW_EXPORT(0x041cce08, &destroyHkPatternV2_9<0x20u, true, true, 0x14u, 4u, false, 0x105baf54u,
                                              0x08u, 4u, false, 0x105baf54u, 36u>);
BOTW_EXPORT(0x042f3ad8, &destroyHkPatternV2_10<0x00u, 0x10442c74u, 0x10u, false, false, 0x14u,
                                               0x10405208u, 0x18u, false, true, 28u>);
BOTW_EXPORT(0x042fabe8, &destroyHkPatternV2_10<0x30u, 0x10405208u, 0x34u, false, true, 0x00u,
                                               0x10443ee8u, 0x14u, false, false, 64u>);
BOTW_EXPORT(0x042f9454,
            &destroyHkPatternV2_11<0x10u, 0x10443d60u, 0x40u, 2u, true, 0x105baf54u, 0x34u, 56u,
                                   true, 0x105baf54u, 0x10u, 0x10404fbcu, 96u>);
BOTW_EXPORT(0x042fa798,
            &destroyHkPatternV2_11<0x10u, 0x10443d60u, 0x40u, 2u, true, 0x105baf54u, 0x34u, 56u,
                                   true, 0x105baf54u, 0x10u, 0x10404fbcu, 96u>);
BOTW_EXPORT(0x03d110a0,
            &destroyHkPatternV2_12<0x4cu, 4u, false, 0x105baf54u, 0x40u, 4u, false, 0x105baf54u,
                                   0x34u, 4u, false, 0x105baf54u, 0x28u, 2u, true, 0x105baf54u,
                                   0x1cu, 2u, true, 0x105baf54u, 0x10u, 2u, true, 0x105baf54u,
                                   0x08u, 0x03f9c210u, 2u, 100u>);
BOTW_EXPORT(0x03e2e6d8,
            &destroyHkPatternV2_14<0x28u, 2u, true, 0x105baf54u, 0x1cu, 48u, true, 0x105baf54u,
                                   0x10u, 2u, true, 0x105baf54u, 0x08u, 0x03f9c210u, 2u, 72u>);
BOTW_EXPORT(0x03e63680,
            &destroyHkPatternV2_15<0x44u, 2u, true, 0x105baf54u, 0x38u, 112u, true, 0x105baf54u,
                                   0x2cu, 64u, true, 0x105baf54u, 0x20u, 8u, false, 0x105baf54u,
                                   0x14u, 8u, false, 0x105baf54u, 0x08u, 2u, true, 0x105baf54u,
                                   0x04u, true, true, 0x00u, true, true, 144u>);
BOTW_EXPORT(
    0x03e652b8,
    &destroyHkPatternV2_16<0x28u, 2u, true, 0x105baf54u, 0x1cu, 2u, true, 0x105baf54u, 0x10u, 2u,
                           true, 0x105baf54u, 0x0cu, true, true, 0x08u, 0x03f9c210u, 2u, 56u>);
BOTW_EXPORT(
    0x03e9b568,
    &destroyHkPatternV2_17<0x3cu, 1u, true, 0x105baf54u, 0x30u, 2u, true, 0x105baf54u, 0x20u, 2u,
                           true, 0x105baf54u, 0x14u, 4u, true, 0x105baf54u, 72u>);
BOTW_EXPORT(0x03eb798c, &destroyHkPatternV2_18<0x20u, 0x03e6604cu, 2u, 0x14u, 16u, false,
                                               0x105baf54u, 0x08u, 16u, false, 0x105baf54u, 496u>);
BOTW_EXPORT(0x0402b0f8,
            &destroyHkPatternV2_22<0x00u, 0x104033a8u, 0x60u, false, true, 0x54u, 16u, false,
                                   0x105baf54u, 0x40u, 48u, true, 0x105baf54u, 112u>);
BOTW_EXPORT(0x0406e47c,
            &destroyHkPatternV2_23<0x08u, 0x1040851cu, 0x2cu, 12u, true, 0x105baf54u, 0x20u, 16u,
                                   false, 0x105baf54u, 0x14u, 12u, true, 0x105baf54u, 56u>);
BOTW_EXPORT(
    0x040a5bf8,
    &destroyHkPatternV2_24<0x00u, 0x1040b0b8u, 0x10u, false, true, 0x7cu, 16u, false, 0x105baf54u,
                           0x78u, 0x03f9c210u, 2u, 0x60u, 8u, false, 0x105baf54u, 136u>);
BOTW_EXPORT(0x040a606c, &destroyHkPatternV2_25<0x1cu, 16u, false, 0x105baf54u, 0x10u, 32u, false,
                                               0x105baf54u, 0x00u, 32u, false, 0x105baf54u, 40u>);
BOTW_EXPORT(
    0x040bb5a8,
    &destroyHkPatternV2_26<0x14u, 0x1040b734u, 0x20u, 0x1040851cu, 0x44u, 12u, true, 0x105baf54u,
                           0x38u, 16u, false, 0x105baf54u, 0x2cu, 12u, true, 0x105baf54u, 80u>);
BOTW_EXPORT(0x042293b8,
            &destroyHkPatternV2_29<0x68u, 2u, true, 0x105baf54u, 0x5cu, 16u, true, 0x105baf54u,
                                   0x50u, 16u, false, 0x105baf54u, 0x44u, 16u, false, 0x105baf54u,
                                   0x38u, 16u, false, 0x105baf54u, 0x08u, 0x03f9c210u, 2u, 116u>);
BOTW_EXPORT(0x0428a1bc,
            &destroyHkPatternV2_31<0x64u, 16u, false, 0x105baf54u, 0x58u, 16u, false, 0x105baf54u,
                                   0x0cu, true, true, 0x08u, true, true, 112u>);
BOTW_EXPORT(
    0x042ee36c,
    &destroyHkPatternV2_32<0x44u, 2u, true, 0x105baf54u, 0x38u, 4u, true, 0x105baf54u, 0x2cu, 4u,
                           true, 0x105baf54u, 0x20u, 4u, true, 0x105baf54u, 0x14u, 2u, true,
                           0x105baf54u, 0x08u, 4u, true, 0x105baf54u, 80u>);
BOTW_EXPORT(0x042f2450, &destroyHkPatternV2_34<0x108u, 0x10444420u, 268u>);
BOTW_EXPORT(0x042f5668,
            &destroyHkPatternV2_35<0x80u, 2u, true, 0x105baf54u, 0x00u, 0x040412f4u, 0u, 160u>);
BOTW_EXPORT(
    0x043025c4,
    &destroyHkPatternV2_37<0x10u, 0x10444698u, 0x30u, 1u, true, 0x105baf54u, 0x24u, 16u, true,
                           0x105baf54u, 0x18u, 16u, false, 0x105baf54u, 0x10u, 0x10404fbcu, 68u>);
