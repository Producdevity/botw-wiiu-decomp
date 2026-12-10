// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace {

template <u32 Off0, u32 Fn0, u32 Arg0>
[[maybe_unused]] void destroyObjPattern0(u8* self, u32 flags) {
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
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1>
[[maybe_unused]] void destroyObjPattern1(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    *reinterpret_cast<be<u32>*>(self + Off0) = Vtbl0;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn1, self + Off1);
#else
    (void)Off1;
    (void)Fn1;
#endif
#if BOTW_GUEST_LAYOUT
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, u32 Fn1, u32 Arg1>
[[maybe_unused]] void destroyObjPattern2(u8* self, u32 flags) {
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

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1, u32 Off2, u32 Fn2, u32 Arg2, u32 Off3, u32 Fn3,
          u32 Arg3>
[[maybe_unused]] void destroyObjPattern3(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    *reinterpret_cast<be<u32>*>(self + Off0) = Vtbl0;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn1, self + Off1);
#else
    (void)Off1;
    (void)Fn1;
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

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1, u32 Arg1>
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

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1, u32 Off2, u32 Fn2, u32 Arg2>
[[maybe_unused]] void destroyObjPattern6(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    *reinterpret_cast<be<u32>*>(self + Off0) = Vtbl0;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn1, self + Off1);
#else
    (void)Off1;
    (void)Fn1;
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

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, u32 Fn1, u32 Arg1, u32 Off2, u32 Fn2, u32 Arg2,
          u32 Off3, u32 Fn3, u32 Arg3>
[[maybe_unused]] void destroyObjPattern7(u8* self, u32 flags) {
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

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, u32 Fn2, u32 Off3, u32 Fn3, u32 Off4,
          u32 Fn4>
[[maybe_unused]] void destroyObjPattern8(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    *reinterpret_cast<be<u32>*>(self + Off0) = Vtbl0;
    *reinterpret_cast<be<u32>*>(self + Off1) = Vtbl1;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn2, self + Off2);
#else
    (void)Off2;
    (void)Fn2;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn3, self + Off3);
#else
    (void)Off3;
    (void)Fn3;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn4, self + Off4);
#else
    (void)Off4;
    (void)Fn4;
#endif
#if BOTW_GUEST_LAYOUT
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1, u32 Off2, u32 Fn2>
[[maybe_unused]] void destroyObjPattern9(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    *reinterpret_cast<be<u32>*>(self + Off0) = Vtbl0;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn1, self + Off1);
#else
    (void)Off1;
    (void)Fn1;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn2, self + Off2);
#else
    (void)Off2;
    (void)Fn2;
#endif
#if BOTW_GUEST_LAYOUT
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Fn0, u32 Off1, u32 Fn1, u32 Arg1, u32 Off2, u32 Fn2, u32 Arg2, u32 Off3,
          u32 Fn3, u32 Arg3>
[[maybe_unused]] void destroyObjPattern10(u8* self, u32 flags) {
    if (self == nullptr)
        return;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn0, self + Off0);
#else
    (void)Off0;
    (void)Fn0;
#endif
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

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, u32 Fn2, u32 Arg2, u32 Off3, u32 Fn3,
          u32 Arg3, u32 Off4, u32 Fn4, u32 Arg4>
[[maybe_unused]] void destroyObjPattern11(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    *reinterpret_cast<be<u32>*>(self + Off0) = Vtbl0;
    *reinterpret_cast<be<u32>*>(self + Off1) = Vtbl1;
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
    botw::abi::call<void>(Fn4, self + Off4, Arg4);
#else
    (void)Off4;
    (void)Fn4;
    (void)Arg4;
#endif
#if BOTW_GUEST_LAYOUT
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1, u32 Arg1, u32 Off2, u32 Fn2, u32 Arg2>
[[maybe_unused]] void destroyObjPattern12(u8* self, u32 flags) {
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

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, u32 Fn2, u32 Off3, u32 Fn3, u32 Arg3,
          u32 Off4, u32 Fn4, u32 Arg4, u32 Off5, u32 Fn5, u32 Arg5>
[[maybe_unused]] void destroyObjPattern13(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    *reinterpret_cast<be<u32>*>(self + Off0) = Vtbl0;
    *reinterpret_cast<be<u32>*>(self + Off1) = Vtbl1;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn2, self + Off2);
#else
    (void)Off2;
    (void)Fn2;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn3, self + Off3, Arg3);
#else
    (void)Off3;
    (void)Fn3;
    (void)Arg3;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn4, self + Off4, Arg4);
#else
    (void)Off4;
    (void)Fn4;
    (void)Arg4;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn5, self + Off5, Arg5);
#else
    (void)Off5;
    (void)Fn5;
    (void)Arg5;
#endif
#if BOTW_GUEST_LAYOUT
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1, u32 Off2, u32 Fn2, u32 Arg2, u32 Off3, u32 Fn3,
          u32 Arg3, u32 Off4, u32 Fn4, u32 Arg4, u32 Off5, u32 Fn5, u32 Arg5>
[[maybe_unused]] void destroyObjPattern14(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    *reinterpret_cast<be<u32>*>(self + Off0) = Vtbl0;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn1, self + Off1);
#else
    (void)Off1;
    (void)Fn1;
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
    botw::abi::call<void>(Fn4, self + Off4, Arg4);
#else
    (void)Off4;
    (void)Fn4;
    (void)Arg4;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn5, self + Off5, Arg5);
#else
    (void)Off5;
    (void)Fn5;
    (void)Arg5;
#endif
#if BOTW_GUEST_LAYOUT
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

} // namespace

BOTW_EXPORT(0x03a9641c, &destroyObjPattern0<0x1cu, 0x03acdd70u, 0u>);
BOTW_EXPORT(0x03adbb98, &destroyObjPattern0<0x00u, 0x0420cd64u, 3u>);
BOTW_EXPORT(0x03adbc00, &destroyObjPattern0<0x00u, 0x0420cd64u, 3u>);
BOTW_EXPORT(0x03ae40bc, &destroyObjPattern0<0x10u, 0x0420cd64u, 12u>);
BOTW_EXPORT(0x03aea5bc, &destroyObjPattern0<0x18u, 0x030dea80u, 2u>);
BOTW_EXPORT(0x03b40434, &destroyObjPattern0<0x340u, 0x0420cd64u, 6u>);
BOTW_EXPORT(0x03b4a460, &destroyObjPattern0<0x14u, 0x03a4da8cu, 0u>);
BOTW_EXPORT(0x03a68658, &destroyObjPattern1<0x2cu, 0x10362320u, 0x00u, 0x03a685acu>);
BOTW_EXPORT(0x03a757e4, &destroyObjPattern1<0x1cu, 0x103624d4u, 0x00u, 0x03a7579cu>);
BOTW_EXPORT(0x03a83798, &destroyObjPattern1<0x28u, 0x10362ab8u, 0x00u, 0x03a836f0u>);
BOTW_EXPORT(0x03a84994, &destroyObjPattern1<0x158u, 0x10362b50u, 0x00u, 0x03a8490cu>);
BOTW_EXPORT(0x03a92190, &destroyObjPattern1<0x18u, 0x1036401cu, 0x00u, 0x03a920e0u>);
BOTW_EXPORT(0x03a9d188, &destroyObjPattern2<0x2dcu, 0x03a75b14u, 2u, 0x184u, 0x03a774c4u, 2u>);
BOTW_EXPORT(0x03ade540, &destroyObjPattern2<0x424u, 0x0420cd64u, 3u, 0x10u, 0x0420cd64u, 3u>);
BOTW_EXPORT(0x03b244b0, &destroyObjPattern2<0x40u, 0x03a774c4u, 2u, 0x00u, 0x03a75b14u, 2u>);
BOTW_EXPORT(0x03a653a8, &destroyObjPattern3<0x00u, 0x10360ef8u, 0x00u, 0x03a65278u, 0x39cu,
                                            0x03a83798u, 2u, 0x370u, 0x03a83798u, 2u>);
BOTW_EXPORT(0x03a7fff8, &destroyObjPattern3<0x32cu, 0x10362a00u, 0x00u, 0x03a7ffa0u, 0x1d0u,
                                            0x03a774c4u, 2u, 0x14u, 0x03a75b14u, 2u>);
BOTW_EXPORT(0x03a90c4c, &destroyObjPattern4<0x1cu, 0x10363f34u, 0x1cu, 0x03acd780u, 0u>);
BOTW_EXPORT(0x03aed144, &destroyObjPattern5<0x44u, 0x03bf6b2cu>);
BOTW_EXPORT(0x03aee760, &destroyObjPattern5<0x00u, 0x03a4d6dcu>);
BOTW_EXPORT(0x03a53f14,
            &destroyObjPattern6<0x00u, 0x1035eef4u, 0x50u, 0x0308ead0u, 0x14u, 0x030bb614u, 2u>);
BOTW_EXPORT(0x03a5b97c, &destroyObjPattern7<0x710u, 0x03a774c4u, 2u, 0x6d0u, 0x03a75b14u, 2u,
                                            0x420u, 0x0420cd64u, 3u, 0x00u, 0x0420cd64u, 24u>);
BOTW_EXPORT(0x03a5d9f4, &destroyObjPattern8<0x00u, 0x10360154u, 0x24u, 0x10360174u, 0x00u,
                                            0x03a5d95cu, 0x1c4u, 0x0308ead0u, 0x1d0u, 0x0308ead0u>);
BOTW_EXPORT(
    0x03a8cbfc,
    &destroyObjPattern12<0x00u, 0x10362db4u, 0xbcu, 0x030bf838u, 2u, 0x04u, 0x030c18dcu, 2u>);
BOTW_EXPORT(
    0x03aa328c,
    &destroyObjPattern13<0x00u, 0x103671bcu, 0x24u, 0x103671dcu, 0x00u, 0x03aa31e0u, 0x114cu,
                         0x03b4c64cu, 2u, 0x3c8u, 0x0420cd64u, 8u, 0x388u, 0x03a75b14u, 2u>);
BOTW_EXPORT(
    0x03abccb8,
    &destroyObjPattern14<0x00u, 0x10369c98u, 0x00u, 0x03abcae0u, 0x46fcu, 0x030bb614u, 2u, 0x46c0u,
                         0x030bb614u, 2u, 0x4684u, 0x030bb614u, 2u, 0x80u, 0x0420cd64u, 128u>);
