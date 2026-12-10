// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace {

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1, u32 Arg1, u32 Off2, u32 Fn2, u32 Arg2>
[[maybe_unused]] void destroyObjPattern0(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    *reinterpret_cast<be<u32>*>(self + Off0) = Vtbl0;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn1, self + Off1, Arg1);
#else
    (void)Off1;
    (void)Fn1;
    (void)Arg1;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn2, self + Off2, Arg2);
#else
    (void)Off2;
    (void)Fn2;
    (void)Arg2;
#endif
#if BOTW_GUEST_LAYOUT
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1, u32 Arg1>
[[maybe_unused]] void destroyObjPattern1(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    *reinterpret_cast<be<u32>*>(self + Off0) = Vtbl0;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn1, self + Off1, Arg1);
#else
    (void)Off1;
    (void)Fn1;
    (void)Arg1;
#endif
#if BOTW_GUEST_LAYOUT
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, u32 Vtbl2, u32 Off3, u32 Fn3,
          u32 Arg3>
[[maybe_unused]] void destroyObjPattern2(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    *reinterpret_cast<be<u32>*>(self + Off0) = Vtbl0;
    *reinterpret_cast<be<u32>*>(self + Off1) = Vtbl1;
    *reinterpret_cast<be<u32>*>(self + Off2) = Vtbl2;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn3, self + Off3, Arg3);
#else
    (void)Off3;
    (void)Fn3;
    (void)Arg3;
#endif
#if BOTW_GUEST_LAYOUT
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, u32 Fn1, u32 Arg1>
[[maybe_unused]] void destroyObjPattern3(u8* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn0, self + Off0, Arg0);
#else
    (void)Off0;
    (void)Fn0;
    (void)Arg0;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn1, self + Off1, Arg1);
#else
    (void)Off1;
    (void)Fn1;
    (void)Arg1;
#endif
#if BOTW_GUEST_LAYOUT
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1, u32 Arg1, u32 Off2, u32 Fn2, u32 Arg2, u32 Off3,
          u32 Fn3, u32 Arg3>
[[maybe_unused]] void destroyObjPattern4(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    *reinterpret_cast<be<u32>*>(self + Off0) = Vtbl0;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn1, self + Off1, Arg1);
#else
    (void)Off1;
    (void)Fn1;
    (void)Arg1;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn2, self + Off2, Arg2);
#else
    (void)Off2;
    (void)Fn2;
    (void)Arg2;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn3, self + Off3, Arg3);
#else
    (void)Off3;
    (void)Fn3;
    (void)Arg3;
#endif
#if BOTW_GUEST_LAYOUT
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Fn0> [[maybe_unused]] void destroyObjPattern5(u8* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn0, self + Off0);
#else
    (void)Off0;
    (void)Fn0;
#endif
#if BOTW_GUEST_LAYOUT
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

} // namespace

BOTW_EXPORT(
    0x030a96a8,
    &destroyObjPattern0<0x18u, 0x10260fc0u, 0x54u, 0x030bb614u, 2u, 0x00u, 0x030a5ab4u, 0u>);
BOTW_EXPORT(
    0x030bdfd8,
    &destroyObjPattern0<0x20u, 0x1027afd8u, 0xc8u, 0x030bd9e4u, 2u, 0x00u, 0x0309d2e0u, 0u>);
BOTW_EXPORT(
    0x030dfe90,
    &destroyObjPattern0<0x18u, 0x1027d260u, 0xd0u, 0x030dea80u, 2u, 0x00u, 0x030bbd6cu, 0u>);
BOTW_EXPORT(0x0308f2c0, &destroyObjPattern1<0x16cu, 0x1027b05cu, 0x2cu, 0x030be524u, 0u>);
BOTW_EXPORT(0x030bc3b4, &destroyObjPattern3<0x3cu, 0x030dee84u, 2u, 0x08u, 0x030dee84u, 2u>);
BOTW_EXPORT(0x030c9d00, &destroyObjPattern4<0x04u, 0x1027bf54u, 0xfcu, 0x030d7a7cu, 2u, 0xa4u,
                                            0x030bb614u, 2u, 0x44u, 0x030bb614u, 2u>);
BOTW_EXPORT(0x030debc8, &destroyObjPattern5<0x00u, 0x030deb88u>);
