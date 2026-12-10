// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace gsys {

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

} // namespace

BOTW_EXPORT(0x039a43b0, &destroyDerived<0x1cu, 0x1034bb80u, 0x03a90c4cu, 0x0308e6d0u>);
BOTW_EXPORT(0x039f65f4, &destroyDerived<0x1cu, 0x10354484u, 0x03b29504u, 0x0308e6d0u>);
BOTW_EXPORT(0x039f6654, &destroyDerived<0x1cu, 0x103544bcu, 0x03b296fcu, 0x0308e6d0u>);
BOTW_EXPORT(0x039f66b4, &destroyDerived<0x1cu, 0x103544f4u, 0x03b29504u, 0x0308e6d0u>);
BOTW_EXPORT(0x039f6714, &destroyDerived<0x1cu, 0x1035452cu, 0x03b296fcu, 0x0308e6d0u>);
BOTW_EXPORT(0x039f6774, &destroyDerived<0x1cu, 0x10354cccu, 0x02c33898u, 0x0308e6d0u>);
BOTW_EXPORT(0x039f67d4, &destroyDerived<0x1cu, 0x10354de4u, 0x02c338f8u, 0x0308e6d0u>);
BOTW_EXPORT(0x03a01dbc, &destroyDerived<0x1cu, 0x1035638cu, 0x03a03114u, 0x0308e6d0u>);
BOTW_EXPORT(0x03a02a58, &destroyDerived<0x1cu, 0x1035614cu, 0x03a98038u, 0x0308e6d0u>);
BOTW_EXPORT(0x03a03114, &destroyDerived<0x1cu, 0x1035626cu, 0x039a43b0u, 0x0308e6d0u>);
BOTW_EXPORT(0x03a0e684, &destroyDerived<0x1cu, 0x103578b0u, 0x03a0fa50u, 0x0308e6d0u>);
BOTW_EXPORT(0x03a0f380, &destroyDerived<0x1cu, 0x10357670u, 0x03a980e4u, 0x0308e6d0u>);
BOTW_EXPORT(0x03a0fa50, &destroyDerived<0x1cu, 0x10357790u, 0x039a43b0u, 0x0308e6d0u>);
BOTW_EXPORT(0x03a1f77c, &destroyDerived<0x1cu, 0x1035a9d8u, 0x03a90c4cu, 0x0308e6d0u>);
BOTW_EXPORT(0x03a1f7fc, &destroyDerived<0x1cu, 0x1035ab10u, 0x03a1f77cu, 0x0308e6d0u>);
BOTW_EXPORT(0x03a1f85c, &destroyDerived<0x1cu, 0x1035ac48u, 0x03a1f77cu, 0x0308e6d0u>);
BOTW_EXPORT(0x039a54dc, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x039a551c, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x039bbd60, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x039bbda0, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x039bc31c, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x039bc35c, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x039c9258, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x039c9298, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x039c930c, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x039c934c, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x039ceff4, &callField1<0x70u, 0x74u, 0x1cu>);
BOTW_EXPORT(0x039e1cd8, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x039e1d18, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x039fac88, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x039facc8, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x03a19b60, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x03a19ba0, &callField1<0x0cu, 0x10u, 0x1cu>);
BOTW_EXPORT(0x039ada70, &destroyDerivedBase<0x030dfefcu>);
BOTW_EXPORT(0x03a00078, &destroyDerivedBase<0x030dfefcu>);
BOTW_EXPORT(0x03a25040, &destroyDerivedBase<0x030dfefcu>);
BOTW_EXPORT(0x03a344b4, &destroyDerivedBase<0x03c49a34u>);
BOTW_EXPORT(0x03a3b538, &destroyDerivedBase<0x03c45880u>);
BOTW_EXPORT(0x03a48674, &destroyDerivedBase<0x03c49a34u>);
BOTW_EXPORT(0x03a4d5b0, &destroyDerivedBase<0x030a5064u>);
BOTW_EXPORT(
    0x039ad35c,
    &destroyDerived2VtblSub<0x0cu, 0x1034bc04u, 0x10u, 0x1034bc14u, 0x03abdcd4u, 0x030a5ab4u>);
BOTW_EXPORT(
    0x039b33bc,
    &destroyDerived2VtblSub<0x0cu, 0x1034c80cu, 0x10u, 0x1034c81cu, 0x03abdcd4u, 0x030a5ab4u>);
BOTW_EXPORT(
    0x039c918c,
    &destroyDerived2VtblSub<0x0cu, 0x103507b4u, 0x10u, 0x103507c4u, 0x03abdcd4u, 0x030a5ab4u>);
BOTW_EXPORT(
    0x039e1638,
    &destroyDerived2VtblSub<0x0cu, 0x103530ecu, 0x10u, 0x103530fcu, 0x03abdcd4u, 0x030a5ab4u>);
BOTW_EXPORT(
    0x03a01b3c,
    &destroyDerived2VtblSub<0x0cu, 0x10355918u, 0x10u, 0x10355928u, 0x03abdcd4u, 0x030a5ab4u>);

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

} // namespace gsys
