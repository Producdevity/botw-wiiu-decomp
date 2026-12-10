// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace agl {

namespace {

template <u32 VtblOff, u32 VtblAddr, u32 BaseDtorAddr, u32 DeleteFnAddr>
[[maybe_unused]] void destroyDerived(u8* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(self + VtblOff) = VtblAddr;
    botw::abi::call<void>(BaseDtorAddr, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(DeleteFnAddr, self);
#else
    (void)BaseDtorAddr;
    (void)DeleteFnAddr;
    (void)flags;
    *reinterpret_cast<be<u32>*>(self + VtblOff) = VtblAddr;
#endif
}

template <u32 FieldOff, u32 VtblOff, u32 VtblSlot> [[maybe_unused]] u32 callField1(u8* self) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = *reinterpret_cast<const be<u32>*>(self + VtblOff);
    const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + VtblSlot);
    botw::abi::call<void>(fn, self + FieldOff);
    return *reinterpret_cast<const be<u32>*>(self + FieldOff);
#else
    (void)VtblOff;
    (void)VtblSlot;
    return *reinterpret_cast<const be<u32>*>(self + FieldOff);
#endif
}

template <u32 FieldOff, u32 VtblOff, u32 VtblSlot> [[maybe_unused]] u32 callField2(void*, u8* obj) {
    return callField1<FieldOff, VtblOff, VtblSlot>(obj);
}

template <u32 BaseDtorAddr> [[maybe_unused]] void destroyDerivedBase(u8* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(BaseDtorAddr, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)BaseDtorAddr;
    (void)flags;
#endif
}

template <u32 Off1, u32 Vtbl1, u32 Off2, u32 Vtbl2, u32 BaseDtorAddr>
[[maybe_unused]] void destroyDerived2Vtbl(u8* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(self + Off1) = Vtbl1;
    *reinterpret_cast<be<u32>*>(self + Off2) = Vtbl2;
    botw::abi::call<void>(BaseDtorAddr, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)BaseDtorAddr;
    (void)flags;
    *reinterpret_cast<be<u32>*>(self + Off1) = Vtbl1;
    *reinterpret_cast<be<u32>*>(self + Off2) = Vtbl2;
#endif
}

template <u32 Off1, u32 Vtbl1, u32 Off2, u32 Vtbl2, u32 SubDtorAddr, u32 BaseDtorAddr>
[[maybe_unused]] void destroyDerived2VtblSub(u8* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(self + Off1) = Vtbl1;
    *reinterpret_cast<be<u32>*>(self + Off2) = Vtbl2;
    botw::abi::call<void>(SubDtorAddr, self);
    botw::abi::call<void>(BaseDtorAddr, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)SubDtorAddr;
    (void)BaseDtorAddr;
    (void)flags;
    *reinterpret_cast<be<u32>*>(self + Off1) = Vtbl1;
    *reinterpret_cast<be<u32>*>(self + Off2) = Vtbl2;
#endif
}

template <u32 VtblOff, u32 VtblAddr, u32 HelperFnAddr, u32 BufOff, u32 FlagOff>
[[maybe_unused]] void destroyAglHeapString(u8* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(self + VtblOff) = VtblAddr;
    if (botw::abi::call<u32>(HelperFnAddr, self) != 0u) {
        const u32 buf = *reinterpret_cast<const be<u32>*>(self + BufOff);
        botw::abi::call<void>(0x0308e6d4u, buf);
    }
    self[FlagOff] = 0u;
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)HelperFnAddr;
    (void)BufOff;
    (void)flags;
    *reinterpret_cast<be<u32>*>(self + VtblOff) = VtblAddr;
    self[FlagOff] = 0u;
#endif
}

} // namespace

BOTW_EXPORT(0x03a97c1c, &destroyDerived<0x1cu, 0x10364da0u, 0x03a90c4cu, 0x0308e6d0u>);
BOTW_EXPORT(0x03a9a0fc, &destroyDerived<0x1cu, 0x1036555cu, 0x03a90c4cu, 0x0308e6d0u>);
BOTW_EXPORT(0x03a9b2dc, &destroyDerived<0x1cu, 0x10365cfcu, 0x03a90c4cu, 0x0308e6d0u>);
BOTW_EXPORT(0x03a8a570, &callField2<0x138u, 0x13cu, 0x1cu>);
BOTW_EXPORT(0x03a9078c, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x03a907cc, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x03a9082c, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x03a9086c, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x03a91d04, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x03a91d44, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x03a96138, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x03a96178, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x03a97554, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x03a97594, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x03a75b14, &destroyDerivedBase<0x030c0778u>);
BOTW_EXPORT(0x03a7e2e4, &destroyDerivedBase<0x03b4ce1cu>);
BOTW_EXPORT(0x03aca2b4, &destroyDerived2Vtbl<0x10u, 0x1036b0e4u, 0x34u, 0x1036b0f4u, 0x03aca288u>);
BOTW_EXPORT(0x03aca320, &destroyDerived2Vtbl<0x10u, 0x1036b184u, 0x34u, 0x1036b194u, 0x03aca288u>);
BOTW_EXPORT(0x03aca38c, &destroyDerived2Vtbl<0x10u, 0x1036af04u, 0x34u, 0x1036af14u, 0x03aca288u>);
BOTW_EXPORT(0x03aca464, &destroyDerived2Vtbl<0x10u, 0x1036b2c4u, 0x34u, 0x1036b2d4u, 0x03aca288u>);
BOTW_EXPORT(0x03aca4d0, &destroyDerived2Vtbl<0x10u, 0x1036b044u, 0x34u, 0x1036b054u, 0x03aca288u>);
BOTW_EXPORT(0x03aca53c, &destroyDerived2Vtbl<0x10u, 0x1036b224u, 0x34u, 0x1036b234u, 0x03aca288u>);
BOTW_EXPORT(
    0x03a5bb68,
    &destroyDerived2VtblSub<0x0cu, 0x1035f0ecu, 0x10u, 0x1035f0fcu, 0x03abdcd4u, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03a5d040,
    &destroyDerived2VtblSub<0x0cu, 0x1035ffd8u, 0x10u, 0x1035ffe8u, 0x03abdcd4u, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03a5f828,
    &destroyDerived2VtblSub<0x0cu, 0x10360204u, 0x10u, 0x10360214u, 0x03abdcd4u, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03a64600,
    &destroyDerived2VtblSub<0x0cu, 0x10360540u, 0x10u, 0x10360550u, 0x03abdcd4u, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03a72718,
    &destroyDerived2VtblSub<0x0cu, 0x10360fb0u, 0x10u, 0x10360fc0u, 0x03abdcd4u, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03a7c648,
    &destroyDerived2VtblSub<0x0cu, 0x10362938u, 0x10u, 0x10362948u, 0x03a7c54cu, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03a8f9c8,
    &destroyDerived2VtblSub<0x0cu, 0x10362cc4u, 0x10u, 0x10362cd4u, 0x03abdcd4u, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03a9d2b8,
    &destroyDerived2VtblSub<0x0cu, 0x10365e18u, 0x10u, 0x10365e28u, 0x03abdcd4u, 0x030a5ab4u>);
BOTW_EXPORT(0x03ad1ca8, &destroyAglHeapString<0x08u, 0x1036c12cu, 0x03ad1da4u, 0x0cu, 0x14u>);
BOTW_EXPORT(0x03ad1df0, &destroyAglHeapString<0x08u, 0x1036c24cu, 0x03ad1eecu, 0x0cu, 0x14u>);
BOTW_EXPORT(0x03ad1f38, &destroyAglHeapString<0x08u, 0x1036c36cu, 0x03ad2034u, 0x0cu, 0x14u>);
BOTW_EXPORT(0x03ad204c, &destroyAglHeapString<0x08u, 0x1036c3fcu, 0x03ad2140u, 0x0cu, 0x14u>);
BOTW_EXPORT(0x03adf844, &destroyAglHeapString<0x08u, 0x1036d034u, 0x03adf940u, 0x0cu, 0x14u>);
BOTW_EXPORT(0x03adf98c, &destroyAglHeapString<0x08u, 0x1036d154u, 0x03adfa88u, 0x0cu, 0x14u>);
BOTW_EXPORT(0x03adfad4, &destroyAglHeapString<0x08u, 0x1036d274u, 0x03adfbd0u, 0x0cu, 0x14u>);
BOTW_EXPORT(0x03adfbe8, &destroyAglHeapString<0x08u, 0x1036d304u, 0x03adfcdcu, 0x0cu, 0x14u>);
BOTW_EXPORT(0x03b0b5e8, &destroyAglHeapString<0x08u, 0x103703d8u, 0x03b0b9bcu, 0x0cu, 0x14u>);

template <u32 BaseDtorAddr> [[maybe_unused]] void destroyDerivedBase(u8* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(BaseDtorAddr, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)BaseDtorAddr;
    (void)flags;
#endif
}

template <u32 Off1, u32 Vtbl1, u32 Off2, u32 Vtbl2, u32 BaseDtorAddr>
[[maybe_unused]] void destroyDerived2Vtbl(u8* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(self + Off1) = Vtbl1;
    *reinterpret_cast<be<u32>*>(self + Off2) = Vtbl2;
    botw::abi::call<void>(BaseDtorAddr, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)BaseDtorAddr;
    (void)flags;
    *reinterpret_cast<be<u32>*>(self + Off1) = Vtbl1;
    *reinterpret_cast<be<u32>*>(self + Off2) = Vtbl2;
#endif
}

template <u32 Off1, u32 Vtbl1, u32 Off2, u32 Vtbl2, u32 SubDtorAddr, u32 BaseDtorAddr>
[[maybe_unused]] void destroyDerived2VtblSub(u8* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(self + Off1) = Vtbl1;
    *reinterpret_cast<be<u32>*>(self + Off2) = Vtbl2;
    botw::abi::call<void>(SubDtorAddr, self);
    botw::abi::call<void>(BaseDtorAddr, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)SubDtorAddr;
    (void)BaseDtorAddr;
    (void)flags;
    *reinterpret_cast<be<u32>*>(self + Off1) = Vtbl1;
    *reinterpret_cast<be<u32>*>(self + Off2) = Vtbl2;
#endif
}

template <u32 VtblOff, u32 VtblAddr, u32 HelperFnAddr, u32 BufOff, u32 FlagOff>
[[maybe_unused]] void destroyAglHeapString(u8* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(self + VtblOff) = VtblAddr;
    if (botw::abi::call<u32>(HelperFnAddr, self) != 0u) {
        const u32 buf = *reinterpret_cast<const be<u32>*>(self + BufOff);
        botw::abi::call<void>(0x0308e6d4u, buf);
    }
    self[FlagOff] = 0u;
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)HelperFnAddr;
    (void)BufOff;
    (void)flags;
    *reinterpret_cast<be<u32>*>(self + VtblOff) = VtblAddr;
    self[FlagOff] = 0u;
#endif
}

} // namespace agl
