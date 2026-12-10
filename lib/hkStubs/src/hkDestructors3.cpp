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

template <bool ZeroField> [[maybe_unused]] inline void releaseHkRefOpt(u8* field_addr) {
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
    if constexpr (ZeroField)
        *reinterpret_cast<be<u32>*>(field_addr) = 0u;
#endif
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Fn1, u32 Arg1,
          u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern0(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    hk::callHkSubDtor(self + Off1, Fn1, Arg1);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern1(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::callHkSubDtor(self + Off0, Fn0, Arg0);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern2(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    freeHkFixedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, u32 Off2, u32 Fn2, u32 Arg2, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern3(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1>(self + Off1);
    hk::callHkSubDtor(self + Off2, Fn2, Arg2);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern4(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1>(self + Off1);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, bool Zero0, u32 Off1, u32 Fn1, u32 Arg1, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern5(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    releaseHkRefOpt<Zero0>(self + Off0);
    hk::callHkSubDtor(self + Off1, Fn1, Arg1);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern6(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::callHkSubDtor(self + Off0, Fn0, Arg0);
    freeHkFixedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern7(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, u32 Vtbl2, u32 Off3, u32 Vtbl3,
          u32 Off4, u32 Vtbl4, u32 Off5, u32 Vtbl5, u32 Off6, u32 Vtbl6, u32 Off7, u32 Vtbl7,
          u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern8(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    hk::writeHkVtbl(self, Off1, Vtbl1);
    hk::writeHkVtbl(self, Off2, Vtbl2);
    hk::writeHkVtbl(self, Off3, Vtbl3);
    hk::writeHkVtbl(self, Off4, Vtbl4);
    hk::writeHkVtbl(self, Off5, Vtbl5);
    hk::writeHkVtbl(self, Off6, Vtbl6);
    hk::writeHkVtbl(self, Off7, Vtbl7);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, u32 Vtbl2, u32 Off3, u32 Fn3,
          u32 Arg3, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern9(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    hk::writeHkVtbl(self, Off1, Vtbl1);
    hk::writeHkVtbl(self, Off2, Vtbl2);
    hk::callHkSubDtor(self + Off3, Fn3, Arg3);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, u32 Off2, u32 Fn2, u32 Arg2, u32 Off3, u32 Fn3,
          u32 Arg3, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern10(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1>(self + Off1);
    hk::callHkSubDtor(self + Off2, Fn2, Arg2);
    hk::callHkSubDtor(self + Off3, Fn3, Arg3);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, bool Zero1, u32 Off2, u32 Fn2, u32 Arg2,
          u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern11(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::callHkSubDtor(self + Off0, Fn0, Arg0);
    releaseHkRefOpt<Zero1>(self + Off1);
    hk::callHkSubDtor(self + Off2, Fn2, Arg2);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, bool Zero1, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern12(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    releaseHkRefOpt<Zero1>(self + Off1);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, u32 Off2, bool Zero2, u32 Off3, bool Zero3,
          u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern13(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1>(self + Off1);
    releaseHkRefOpt<Zero2>(self + Off2);
    releaseHkRefOpt<Zero3>(self + Off3);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, bool Zero0, u32 Off1, bool Zero1, u32 Off2, bool Zero2, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern14(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    releaseHkRefOpt<Zero0>(self + Off0);
    releaseHkRefOpt<Zero1>(self + Off1);
    releaseHkRefOpt<Zero2>(self + Off2);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, u32 Fn1, u32 Arg1, u32 Off2, u32 Fn2, u32 Arg2,
          u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern15(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::callHkSubDtor(self + Off0, Fn0, Arg0);
    hk::callHkSubDtor(self + Off1, Fn1, Arg1);
    hk::callHkSubDtor(self + Off2, Fn2, Arg2);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, bool Zero1, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern16(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::callHkSubDtor(self + Off0, Fn0, Arg0);
    releaseHkRefOpt<Zero1>(self + Off1);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, bool Zero0, u32 Off1, bool Zero1, u32 Off2, u32 Fn2, u32 Arg2, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern17(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    releaseHkRefOpt<Zero0>(self + Off0);
    releaseHkRefOpt<Zero1>(self + Off1);
    hk::callHkSubDtor(self + Off2, Fn2, Arg2);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, u32 Off2, u32 Vtbl2, u32 Off3, bool Zero3,
          u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern18(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1>(self + Off1);
    hk::writeHkVtbl(self, Off2, Vtbl2);
    releaseHkRefOpt<Zero3>(self + Off3);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1, u32 Arg1, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern19(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    hk::callHkSubDtor(self + Off1, Fn1, Arg1);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, bool Zero1, u32 Off2, bool Zero2,
          u32 Off3, bool Zero3, u32 Off4, bool Zero4, u32 Off5, bool Zero5, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern20(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    releaseHkRefOpt<Zero1>(self + Off1);
    releaseHkRefOpt<Zero2>(self + Off2);
    releaseHkRefOpt<Zero3>(self + Off3);
    releaseHkRefOpt<Zero4>(self + Off4);
    releaseHkRefOpt<Zero5>(self + Off5);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, bool Zero0, u32 Off1, bool Zero1, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern21(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    releaseHkRefOpt<Zero0>(self + Off0);
    releaseHkRefOpt<Zero1>(self + Off1);
    freeHkFixedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern22(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, u32 Fn1, u32 Arg1, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern23(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::callHkSubDtor(self + Off0, Fn0, Arg0);
    hk::callHkSubDtor(self + Off1, Fn1, Arg1);
    freeHkFixedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, u32 Fn2, u32 Arg2, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern24(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    hk::writeHkVtbl(self, Off1, Vtbl1);
    hk::callHkSubDtor(self + Off2, Fn2, Arg2);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, u32 Vtbl2, u32 Off3, u32 Vtbl3,
          u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern25(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    hk::writeHkVtbl(self, Off1, Vtbl1);
    hk::writeHkVtbl(self, Off2, Vtbl2);
    hk::writeHkVtbl(self, Off3, Vtbl3);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern26(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1>(self + Off1);
    freeHkFixedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, u32 Off2, bool Zero2, u32 Off3, bool Zero3,
          u32 Off4, u32 Elem4, bool Mask4, u32 Router4, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern27(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1>(self + Off1);
    releaseHkRefOpt<Zero2>(self + Off2);
    releaseHkRefOpt<Zero3>(self + Off3);
    clearHkArrayFieldRouter<Router4>(self + Off4, Elem4, Mask4);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, u32 Vtbl2, u32 Off3, u32 Vtbl3,
          u32 Off4, u32 Vtbl4, u32 Off5, u32 Fn5, u32 Arg5, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern28(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    hk::writeHkVtbl(self, Off1, Vtbl1);
    hk::writeHkVtbl(self, Off2, Vtbl2);
    hk::writeHkVtbl(self, Off3, Vtbl3);
    hk::writeHkVtbl(self, Off4, Vtbl4);
    hk::callHkSubDtor(self + Off5, Fn5, Arg5);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, u32 Fn1, u32 Arg1, u32 Off2, u32 Elem2, bool Mask2,
          u32 Router2, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern29(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::callHkSubDtor(self + Off0, Fn0, Arg0);
    hk::callHkSubDtor(self + Off1, Fn1, Arg1);
    clearHkArrayFieldRouter<Router2>(self + Off2, Elem2, Mask2);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, u32 Off2, bool Zero2, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern30(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1>(self + Off1);
    releaseHkRefOpt<Zero2>(self + Off2);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, u32 Fn1, u32 Arg1, u32 Off2, bool Zero2, u32 Off3,
          u32 Fn3, u32 Arg3, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern31(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::callHkSubDtor(self + Off0, Fn0, Arg0);
    hk::callHkSubDtor(self + Off1, Fn1, Arg1);
    releaseHkRefOpt<Zero2>(self + Off2);
    hk::callHkSubDtor(self + Off3, Fn3, Arg3);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, u32 Fn1, u32 Arg1, u32 Off2, bool Zero2, u32 Off3,
          bool Zero3, u32 Off4, bool Zero4, u32 Off5, u32 Fn5, u32 Arg5, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern32(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::callHkSubDtor(self + Off0, Fn0, Arg0);
    hk::callHkSubDtor(self + Off1, Fn1, Arg1);
    releaseHkRefOpt<Zero2>(self + Off2);
    releaseHkRefOpt<Zero3>(self + Off3);
    releaseHkRefOpt<Zero4>(self + Off4);
    hk::callHkSubDtor(self + Off5, Fn5, Arg5);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, bool Zero1, u32 Off2, bool Zero2, u32 Off3,
          bool Zero3, u32 Off4, u32 Fn4, u32 Arg4, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern33(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::callHkSubDtor(self + Off0, Fn0, Arg0);
    releaseHkRefOpt<Zero1>(self + Off1);
    releaseHkRefOpt<Zero2>(self + Off2);
    releaseHkRefOpt<Zero3>(self + Off3);
    hk::callHkSubDtor(self + Off4, Fn4, Arg4);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, u32 Fn1, u32 Arg1, u32 Off2, u32 Fn2, u32 Arg2,
          u32 Off3, u32 Fn3, u32 Arg3, u32 Off4, u32 Fn4, u32 Arg4, u32 Off5, bool Zero5, u32 Off6,
          u32 Fn6, u32 Arg6, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern34(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::callHkSubDtor(self + Off0, Fn0, Arg0);
    hk::callHkSubDtor(self + Off1, Fn1, Arg1);
    hk::callHkSubDtor(self + Off2, Fn2, Arg2);
    hk::callHkSubDtor(self + Off3, Fn3, Arg3);
    hk::callHkSubDtor(self + Off4, Fn4, Arg4);
    releaseHkRefOpt<Zero5>(self + Off5);
    hk::callHkSubDtor(self + Off6, Fn6, Arg6);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, bool Zero1, u32 Off2, u32 Fn2, u32 Arg2, u32 Off3,
          bool Zero3, u32 Off4, u32 Fn4, u32 Arg4, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern35(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::callHkSubDtor(self + Off0, Fn0, Arg0);
    releaseHkRefOpt<Zero1>(self + Off1);
    hk::callHkSubDtor(self + Off2, Fn2, Arg2);
    releaseHkRefOpt<Zero3>(self + Off3);
    hk::callHkSubDtor(self + Off4, Fn4, Arg4);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, u32 Off2, bool Zero2, u32 Off3, u32 Fn3,
          u32 Arg3, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern36(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1>(self + Off1);
    releaseHkRefOpt<Zero2>(self + Off2);
    hk::callHkSubDtor(self + Off3, Fn3, Arg3);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, u32 Off2, bool Zero2, u32 Off3, u32 Elem3,
          bool Mask3, u32 Router3, u32 Off4, u32 Fn4, u32 Arg4, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern37(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1>(self + Off1);
    releaseHkRefOpt<Zero2>(self + Off2);
    clearHkArrayFieldRouter<Router3>(self + Off3, Elem3, Mask3);
    hk::callHkSubDtor(self + Off4, Fn4, Arg4);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, bool Zero1, u32 Off2, bool Zero2, u32 Off3, bool Zero3,
          u32 Off4, u32 Fn4, u32 Arg4, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern38(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    releaseHkRefOpt<Zero1>(self + Off1);
    releaseHkRefOpt<Zero2>(self + Off2);
    releaseHkRefOpt<Zero3>(self + Off3);
    hk::callHkSubDtor(self + Off4, Fn4, Arg4);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Elem1, bool Mask1, u32 Router1, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern39(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, bool Zero2, u32 Off3, bool Zero3,
          u32 Off4, u32 Vtbl4, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern40(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    hk::writeHkVtbl(self, Off1, Vtbl1);
    releaseHkRefOpt<Zero2>(self + Off2);
    releaseHkRefOpt<Zero3>(self + Off3);
    hk::writeHkVtbl(self, Off4, Vtbl4);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern41(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::writeHkVtbl(self, Off0, Vtbl0);
    hk::writeHkVtbl(self, Off1, Vtbl1);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, u32 Elem1, bool Mask1, u32 Router1,
          u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern42(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::callHkSubDtor(self + Off0, Fn0, Arg0);
    clearHkArrayFieldRouter<Router1>(self + Off1, Elem1, Mask1);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Elem0, bool Mask0, u32 Router0, u32 Off1, u32 Fn1, u32 Arg1, u32 Off2,
          u32 Fn2, u32 Arg2, u32 Off3, u32 Fn3, u32 Arg3, u32 Off4, u32 Fn4, u32 Arg4,
          u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern43(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    clearHkArrayFieldRouter<Router0>(self + Off0, Elem0, Mask0);
    hk::callHkSubDtor(self + Off1, Fn1, Arg1);
    hk::callHkSubDtor(self + Off2, Fn2, Arg2);
    hk::callHkSubDtor(self + Off3, Fn3, Arg3);
    hk::callHkSubDtor(self + Off4, Fn4, Arg4);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, u32 Fn1, u32 Arg1, u32 Off2, bool Zero2, u32 Off3,
          u32 Fn3, u32 Arg3, u32 Off4, bool Zero4, u32 Off5, u32 Fn5, u32 Arg5, u32 FallbackSize>
[[maybe_unused]] void destroyHkPattern44(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    hk::callHkSubDtor(self + Off0, Fn0, Arg0);
    hk::callHkSubDtor(self + Off1, Fn1, Arg1);
    releaseHkRefOpt<Zero2>(self + Off2);
    hk::callHkSubDtor(self + Off3, Fn3, Arg3);
    releaseHkRefOpt<Zero4>(self + Off4);
    hk::callHkSubDtor(self + Off5, Fn5, Arg5);
    hk::freeHkReferencedObject(self, flags, FallbackSize);
}

} // namespace

BOTW_EXPORT(0x03cebe20,
            &destroyHkPattern0<0x10u, 16u, false, 0x105baf54u, 0x00u, 0x03cf0f34u, 0u, 48u>);
BOTW_EXPORT(0x03d242c8,
            &destroyHkPattern0<0x10u, 8u, false, 0x105baf54u, 0x08u, 0x03f9c210u, 2u, 44u>);
BOTW_EXPORT(0x03d68604,
            &destroyHkPattern0<0x10u, 4u, false, 0x105baf54u, 0x08u, 0x03f9c210u, 2u, 40u>);
BOTW_EXPORT(0x03d697b8,
            &destroyHkPattern0<0x10u, 4u, false, 0x105baf54u, 0x08u, 0x03f9c210u, 2u, 36u>);
BOTW_EXPORT(0x03e359e8,
            &destroyHkPattern0<0x10u, 4u, false, 0x105baf54u, 0x00u, 0x03cf0f34u, 0u, 44u>);
BOTW_EXPORT(0x040665a8,
            &destroyHkPattern0<0xc0u, 4u, false, 0x105baf54u, 0x00u, 0x04078b4cu, 0u, 208u>);
BOTW_EXPORT(0x041a6894,
            &destroyHkPattern0<0x54u, 4u, false, 0x105baf54u, 0x00u, 0x043130dcu, 0u, 96u>);
BOTW_EXPORT(0x0422ce84,
            &destroyHkPattern0<0x10u, 20u, true, 0x105baf54u, 0x00u, 0x03cf0f34u, 0u, 28u>);
BOTW_EXPORT(0x0422e710,
            &destroyHkPattern0<0x10u, 32u, false, 0x105baf54u, 0x00u, 0x03cf0f34u, 0u, 32u>);
BOTW_EXPORT(0x04230d54,
            &destroyHkPattern0<0x10u, 32u, false, 0x105baf54u, 0x00u, 0x03cf0f34u, 0u, 32u>);
BOTW_EXPORT(0x042318e0,
            &destroyHkPattern0<0x10u, 16u, false, 0x105baf54u, 0x00u, 0x03cf0f34u, 0u, 28u>);
BOTW_EXPORT(0x04232b34,
            &destroyHkPattern0<0x10u, 16u, false, 0x105baf54u, 0x00u, 0x03cf0f34u, 0u, 44u>);
BOTW_EXPORT(0x0423726c,
            &destroyHkPattern0<0x10u, 12u, true, 0x105baf54u, 0x00u, 0x03cf0f34u, 0u, 28u>);
BOTW_EXPORT(0x04238530,
            &destroyHkPattern0<0x10u, 12u, true, 0x105baf54u, 0x00u, 0x03cf0f34u, 0u, 28u>);
BOTW_EXPORT(0x042ef160,
            &destroyHkPattern0<0x80u, 4u, false, 0x105baf54u, 0x00u, 0x040412f4u, 0u, 144u>);
BOTW_EXPORT(0x0431936c,
            &destroyHkPattern0<0x150u, 4u, false, 0x105baf54u, 0x00u, 0x04078b4cu, 0u, 352u>);
BOTW_EXPORT(0x03ce7338, &destroyHkPattern1<0x00u, 0x03cefb44u, 0u, 240u>);
BOTW_EXPORT(0x03ceae84, &destroyHkPattern1<0x00u, 0x03cefb44u, 0u, 240u>);
BOTW_EXPORT(0x03cf0f34, &destroyHkPattern1<0x08u, 0x03f9c210u, 2u, 16u>);
BOTW_EXPORT(0x03cf1a80, &destroyHkPattern1<0x08u, 0x03f9c210u, 2u, 68u>);
BOTW_EXPORT(0x03d686f8, &destroyHkPattern1<0x08u, 0x03f9c210u, 2u, 68u>);
BOTW_EXPORT(0x03e62024, &destroyHkPattern1<0x10u, 0x03e63680u, 2u, 160u>);
BOTW_EXPORT(0x03edc0a4, &destroyHkPattern1<0x00u, 0x03edd10cu, 0u, 144u>);
BOTW_EXPORT(0x0407cf10, &destroyHkPattern1<0x00u, 0x0406eb54u, 0u, 544u>);
BOTW_EXPORT(0x041e25a4, &destroyHkPattern1<0x00u, 0x041fb7a0u, 0u, 228u>);
BOTW_EXPORT(0x03eb4658, &destroyHkPattern2<0x00u, 48u, true, 0x105baf50u, 12u>);
BOTW_EXPORT(0x03eb4724, &destroyHkPattern2<0x00u, 20u, true, 0x105baf50u, 12u>);
BOTW_EXPORT(0x03ff1154, &destroyHkPattern2<0x08u, 4u, false, 0x105baf54u, 68u>);
BOTW_EXPORT(0x041d48f8, &destroyHkPattern2<0x00u, 1u, true, 0x105baf54u, 12u>);
BOTW_EXPORT(0x041d4b30, &destroyHkPattern2<0x00u, 1u, true, 0x105baf50u, 140u>);
BOTW_EXPORT(0x041e4334, &destroyHkPattern2<0x00u, 1u, true, 0x105baf54u, 44u>);
BOTW_EXPORT(0x041ebc5c, &destroyHkPattern2<0x00u, 1u, true, 0x105baf50u, 12u>);
BOTW_EXPORT(0x042b1a1c, &destroyHkPattern2<0x04u, 112u, true, 0x105baf54u, 16u>);
BOTW_EXPORT(0x042d6e00, &destroyHkPattern2<0x00u, 4u, false, 0x105baf54u, 12u>);
BOTW_EXPORT(0x043130dc,
            &destroyHkPattern3<0x00u, 0x1044c9f8u, 0x18u, true, 0x14u, 0x03f9c210u, 2u, 28u>);
BOTW_EXPORT(0x03e736a0, &destroyHkPattern4<0x08u, 0x103f7044u, 0x0cu, true, 16u>);
BOTW_EXPORT(0x03f6edd8, &destroyHkPattern5<0x90u, true, 0x00u, 0x03edc0a4u, 0u, 160u>);
BOTW_EXPORT(0x042426fc, &destroyHkPattern5<0x0cu, true, 0x08u, 0x03f9c210u, 2u, 20u>);
BOTW_EXPORT(0x04242800, &destroyHkPattern5<0x10u, true, 0x0cu, 0x03f9c210u, 2u, 20u>);
BOTW_EXPORT(0x03f7a8dc, &destroyHkPattern6<0x00u, 0x03f91d58u, 0u, 4u>);
BOTW_EXPORT(0x03f7a95c, &destroyHkPattern6<0x00u, 0x03f91d58u, 0u, 4u>);
BOTW_EXPORT(0x03f7a9dc, &destroyHkPattern6<0x00u, 0x03f91d58u, 0u, 4u>);
BOTW_EXPORT(0x0400a9e8, &destroyHkPattern7<0x0cu, 8u, false, 0x105baf54u, 56u>);
BOTW_EXPORT(0x0431364c, &destroyHkPattern7<0x20u, 48u, true, 0x105baf54u, 96u>);
BOTW_EXPORT(0x04319c70, &destroyHkPattern7<0x20u, 48u, true, 0x105baf54u, 64u>);
BOTW_EXPORT(0x04030ed0,
            &destroyHkPattern8<0x08u, 0x10403974u, 0x10u, 0x104039b4u, 0x0cu, 0x1040398cu, 0x14u,
                               0x104039ccu, 0x08u, 0x10402298u, 0x0cu, 0x104022b0u, 0x10u,
                               0x104022d8u, 0x14u, 0x104022f0u, 256u>);
BOTW_EXPORT(0x0403cff0,
            &destroyHkPattern8<0x08u, 0x10404560u, 0x10u, 0x104045a0u, 0x0cu, 0x10404578u, 0x14u,
                               0x104045b8u, 0x08u, 0x10402298u, 0x0cu, 0x104022b0u, 0x10u,
                               0x104022d8u, 0x14u, 0x104022f0u, 48u>);
BOTW_EXPORT(0x0432e3f0,
            &destroyHkPattern8<0x08u, 0x10455364u, 0x10u, 0x104553a4u, 0x0cu, 0x1045537cu, 0x14u,
                               0x104553bcu, 0x08u, 0x10402298u, 0x0cu, 0x104022b0u, 0x10u,
                               0x104022d8u, 0x14u, 0x104022f0u, 180u>);
BOTW_EXPORT(0x0419d7d0, &destroyHkPattern9<0x1cu, 0x104102b8u, 0x20u, 0x10410300u, 0x28u,
                                           0x10410320u, 0x00u, 0x041a0d1cu, 0u, 52u>);
BOTW_EXPORT(0x041a4098, &destroyHkPattern9<0x1cu, 0x10410c2cu, 0x20u, 0x10410c74u, 0x28u,
                                           0x10410c94u, 0x00u, 0x041a0d1cu, 0u, 52u>);
BOTW_EXPORT(0x03e5d200, &destroyHkPattern10<0x00u, 0x103f3cb8u, 0x10u, false, 0x0cu, 0x03f9c210u,
                                            2u, 0x08u, 0x03f9c210u, 2u, 20u>);
BOTW_EXPORT(0x03e5d470, &destroyHkPattern10<0x00u, 0x103f3e4cu, 0x10u, false, 0x0cu, 0x03f9c210u,
                                            2u, 0x08u, 0x03f9c210u, 2u, 20u>);
BOTW_EXPORT(0x03e60aec,
            &destroyHkPattern11<0x54u, 0x03f9c210u, 2u, 0x50u, true, 0x08u, 0x03f9c210u, 2u, 96u>);
BOTW_EXPORT(0x042442dc,
            &destroyHkPattern11<0x14u, 0x03f9c210u, 2u, 0x0cu, true, 0x08u, 0x03f9c210u, 2u, 28u>);
BOTW_EXPORT(
    0x04062250,
    &destroyHkPattern13<0x00u, 0x10407424u, 0xf0u, false, 0xf4u, false, 0xf8u, false, 384u>);
BOTW_EXPORT(0x041c36e4, &destroyHkPattern15<0x18u, 0x03f9c210u, 2u, 0x14u, 0x03f9c210u, 2u, 0x00u,
                                            0x041c2d00u, 0u, 28u>);
BOTW_EXPORT(0x041c6de4, &destroyHkPattern15<0x10u, 0x03f9c210u, 2u, 0x0cu, 0x03f9c210u, 2u, 0x08u,
                                            0x03f9c210u, 2u, 20u>);
BOTW_EXPORT(0x0424234c, &destroyHkPattern16<0x0cu, 0x03f9c210u, 2u, 0x08u, true, 16u>);
BOTW_EXPORT(0x04242e18, &destroyHkPattern16<0x0cu, 0x03f9c210u, 2u, 0x08u, true, 16u>);
BOTW_EXPORT(0x04242580, &destroyHkPattern17<0x10u, true, 0x0cu, true, 0x08u, 0x03f9c210u, 2u, 20u>);
BOTW_EXPORT(0x042443ec, &destroyHkPattern17<0x10u, true, 0x0cu, true, 0x08u, 0x03f9c210u, 2u, 24u>);
BOTW_EXPORT(0x03e5da0c, &destroyHkPattern19<0x08u, 0x103f4184u, 0x08u, 0x03e5db10u, 0u, 24u>);
BOTW_EXPORT(0x03e780fc, &destroyHkPattern21<0x80u, true, 0x7cu, true, 144u>);
BOTW_EXPORT(0x03f27b18, &destroyHkPattern22<0x10u, 0x103fb104u, 128u>);
BOTW_EXPORT(0x03f7b264, &destroyHkPattern23<0x24u, 0x03fa37d8u, 2u, 0x08u, 0x03fa3b2cu, 2u, 128u>);
BOTW_EXPORT(0x0401c3ac, &destroyHkPattern25<0x08u, 0x10402298u, 0x10u, 0x104022d8u, 0x0cu,
                                            0x104022b0u, 0x14u, 0x104022f0u, 48u>);
BOTW_EXPORT(0x04044c40, &destroyHkPattern26<0x00u, 0x10405208u, 0x04u, false, 8u>);
BOTW_EXPORT(0x0406476c, &destroyHkPattern27<0x00u, 0x104076c8u, 0x100u, false, 0x104u, false,
                                            0x108u, false, 0x280u, 1u, true, 0x105baf54u, 656u>);
BOTW_EXPORT(0x040bb73c,
            &destroyHkPattern28<0x08u, 0x1040b858u, 0x0cu, 0x1040b870u, 0x10u, 0x1040b898u, 0x14u,
                                0x1040b8b0u, 0x40u, 0x1040b8c8u, 0x00u, 0x040c7794u, 0u, 68u>);
BOTW_EXPORT(0x041c701c, &destroyHkPattern29<0x1cu, 0x03f9c210u, 2u, 0x18u, 0x03f9c210u, 2u, 0x0cu,
                                            1u, true, 0x105baf54u, 32u>);
BOTW_EXPORT(0x042414a4, &destroyHkPattern31<0x20u, 0x03f9c210u, 2u, 0x14u, 0x03f9c210u, 2u, 0x0cu,
                                            true, 0x08u, 0x03f9c210u, 2u, 40u>);
BOTW_EXPORT(0x042415c0,
            &destroyHkPattern32<0x28u, 0x03f9c210u, 2u, 0x1cu, 0x03f9c210u, 2u, 0x14u, true, 0x10u,
                                true, 0x0cu, true, 0x08u, 0x03f9c210u, 2u, 48u>);
BOTW_EXPORT(0x04242ae0, &destroyHkPattern33<0x1cu, 0x03f9c210u, 2u, 0x14u, true, 0x10u, true, 0x0cu,
                                            true, 0x08u, 0x03f9c210u, 2u, 36u>);
BOTW_EXPORT(0x04242cd8,
            &destroyHkPattern34<0x44u, 0x03f9c210u, 2u, 0x38u, 0x03f9c210u, 2u, 0x2cu, 0x03f9c210u,
                                2u, 0x1cu, 0x03f9c210u, 2u, 0x14u, 0x03f9c210u, 2u, 0x0cu, true,
                                0x08u, 0x03f9c210u, 2u, 72u>);
BOTW_EXPORT(0x04244568, &destroyHkPattern35<0x24u, 0x03f9c210u, 2u, 0x1cu, true, 0x18u, 0x03f9c210u,
                                            2u, 0x10u, true, 0x08u, 0x03f9c210u, 2u, 48u>);
BOTW_EXPORT(0x0427cfbc, &destroyHkPattern36<0x08u, 0x10434eb0u, 0x50u, true, 0x3cu, true, 0x00u,
                                            0x03edfd50u, 0u, 240u>);
BOTW_EXPORT(0x0427eae4, &destroyHkPattern37<0x08u, 0x104350b4u, 0x70u, true, 0x40u, true, 0x34u,
                                            32u, false, 0x105baf54u, 0x00u, 0x03edfd50u, 0u, 128u>);
BOTW_EXPORT(0x0428969c, &destroyHkPattern38<0x08u, 0x10435304u, 0x38u, true, 0x34u, true, 0x30u,
                                            true, 0x00u, 0x03edfd50u, 0u, 100u>);
BOTW_EXPORT(0x042e8844,
            &destroyHkPattern39<0x08u, 0x104415a4u, 0x0cu, 4u, false, 0x105baf54u, 28u>);
BOTW_EXPORT(0x04335a30, &destroyHkPattern41<0x00u, 0x10458310u, 0x08u, 0x10458348u, 16u>);
BOTW_EXPORT(0x04342834,
            &destroyHkPattern42<0x1cu, 0x03f9c210u, 2u, 0x10u, 1u, true, 0x105baf54u, 32u>);
BOTW_EXPORT(
    0x043431d4,
    &destroyHkPattern43<0x1cu, 1u, true, 0x105baf54u, 0x18u, 0x03f9c210u, 2u, 0x14u, 0x03f9c210u,
                        2u, 0x10u, 0x03f9c210u, 2u, 0x08u, 0x03f9c210u, 2u, 40u>);
BOTW_EXPORT(0x04344dec,
            &destroyHkPattern44<0x2cu, 0x03f9c210u, 2u, 0x20u, 0x03f9c210u, 2u, 0x18u, true, 0x14u,
                                0x03f9c210u, 2u, 0x0cu, true, 0x08u, 0x03f9c210u, 2u, 64u>);
