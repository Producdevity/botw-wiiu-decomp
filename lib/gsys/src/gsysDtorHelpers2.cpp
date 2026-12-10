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

template <u32 Off0, u32 Fn0, u32 Arg0, u32 Off1, u32 Fn1, u32 Arg1>
[[maybe_unused]] void destroyObjPattern1(u8* self, u32 flags) {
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

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1, u32 Off2, u32 Fn2, u32 Off3, u32 Fn3, u32 Arg3>
[[maybe_unused]] void destroyObjPattern2(u8* self, u32 flags) {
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

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, u32 Fn2, u32 Off3, u32 Fn3, u32 Arg3>
[[maybe_unused]] void destroyObjPattern3(u8* self, u32 flags) {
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
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Fn0> [[maybe_unused]] void destroyObjPattern4(u8* self, u32 flags) {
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

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, u32 Fn2, u32 Off3, u32 Fn3, u32 Arg3,
          u32 Off4, u32 Fn4, u32 Arg4>
[[maybe_unused]] void destroyObjPattern5(u8* self, u32 flags) {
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
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1>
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
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Fn0, u32 Off1, u32 Fn1, u32 Arg1, u32 Off2, u32 Fn2, u32 Arg2, u32 Off3,
          u32 Fn3, u32 Arg3, u32 Off4, u32 Fn4, u32 Arg4, u32 Off5, u32 Fn5, u32 Arg5>
[[maybe_unused]] void destroyObjPattern7(u8* self, u32 flags) {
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

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1, u32 Off2, u32 Fn2, u32 Arg2>
[[maybe_unused]] void destroyObjPattern8(u8* self, u32 flags) {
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
          u32 Off3, u32 Fn3, u32 Arg3, u32 Off4, u32 Fn4, u32 Arg4>
[[maybe_unused]] void destroyObjPattern9(u8* self, u32 flags) {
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
[[maybe_unused]] void destroyObjPattern10(u8* self, u32 flags) {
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

} // namespace

BOTW_EXPORT(0x039baa48, &destroyObjPattern0<0x20u, 0x0420cd64u, 4u>);
BOTW_EXPORT(0x03a09478, &destroyObjPattern0<0x1440u, 0x030bb614u, 2u>);
BOTW_EXPORT(0x03a175c8, &destroyObjPattern0<0x20u, 0x0420cd64u, 4u>);
BOTW_EXPORT(0x03a1c3e4, &destroyObjPattern0<0x14u, 0x0420cd64u, 1u>);
BOTW_EXPORT(0x03a36438, &destroyObjPattern0<0x10u, 0x03a42fa0u, 2u>);
BOTW_EXPORT(0x039a2c68, &destroyObjPattern1<0x80u, 0x0420cd64u, 8u, 0x34u, 0x030bb614u, 2u>);
BOTW_EXPORT(0x03a0e5d8, &destroyObjPattern1<0x158u, 0x03a75b14u, 2u, 0x00u, 0x03a774c4u, 2u>);
BOTW_EXPORT(0x03a4c920, &destroyObjPattern1<0x44u, 0x03a774c4u, 2u, 0x04u, 0x03a75b14u, 2u>);
BOTW_EXPORT(0x039d961c, &destroyObjPattern2<0x54u, 0x10352e28u, 0x00u, 0x0308ead0u, 0x0cu,
                                            0x0308ead0u, 0x18u, 0x030bb614u, 2u>);
BOTW_EXPORT(0x039d968c, &destroyObjPattern2<0x54u, 0x10352e38u, 0x00u, 0x0308ead0u, 0x0cu,
                                            0x0308ead0u, 0x18u, 0x030bb614u, 2u>);
BOTW_EXPORT(0x039d96fc, &destroyObjPattern2<0x54u, 0x10352e48u, 0x00u, 0x0308ead0u, 0x0cu,
                                            0x0308ead0u, 0x18u, 0x030bb614u, 2u>);
BOTW_EXPORT(0x039b32f8, &destroyObjPattern3<0x14u, 0x1034c80cu, 0x18u, 0x1034c81cu, 0x08u,
                                            0x03abdcd4u, 0x08u, 0x030a5ab4u, 0u>);
BOTW_EXPORT(0x03a14cac, &destroyObjPattern3<0x50u, 0x10357d24u, 0x28u, 0x10357d44u, 0x00u,
                                            0x0309f8ccu, 0x1cu, 0x030a5ab4u, 0u>);
BOTW_EXPORT(0x03a0026c, &destroyObjPattern4<0x00u, 0x03a001acu>);
BOTW_EXPORT(0x03a42fa0, &destroyObjPattern4<0x00u, 0x03a42f58u>);
BOTW_EXPORT(0x039dab2c,
            &destroyObjPattern5<0x528u, 0x103530ecu, 0x52cu, 0x103530fcu, 0x51cu, 0x03abdcd4u,
                                0x51cu, 0x030a5ab4u, 0u, 0x00u, 0x03b11290u, 2u>);
BOTW_EXPORT(0x039f5a0c, &destroyObjPattern6<0x00u, 0x1035439cu, 0x08u, 0x0308ead0u>);
BOTW_EXPORT(
    0x03a054d8,
    &destroyObjPattern7<0x00u, 0x03a0549cu, 0x448u, 0x03a77990u, 2u, 0x2f0u, 0x03a774c4u, 2u,
                        0x198u, 0x03a774c4u, 2u, 0x40u, 0x03a774c4u, 2u, 0x00u, 0x03a75b14u, 2u>);
BOTW_EXPORT(0x03a153bc,
            &destroyObjPattern8<0x74u, 0x103584b4u, 0x88u, 0x0308ead0u, 0x00u, 0x039992f8u, 0u>);
BOTW_EXPORT(0x03a224f8,
            &destroyObjPattern9<0x930u, 0x03a8cbfcu, 2u, 0x28cu, 0x03a86dc4u, 2u, 0x23cu,
                                0x0420cd64u, 2u, 0x230u, 0x0399e498u, 2u, 0x30u, 0x0399bb10u, 2u>);
BOTW_EXPORT(
    0x03a42370,
    &destroyObjPattern10<0x54u, 0x1035d9b0u, 0x00u, 0x03b9505cu, 0u, 0x00u, 0x03b94ce0u, 0u>);
