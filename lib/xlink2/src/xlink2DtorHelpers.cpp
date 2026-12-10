// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace {

template <u32 Off0, u32 Fn0> [[maybe_unused]] void destroyObjPattern0(u8* self, u32 flags) {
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

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, u32 Vtbl2, u32 Off3, u32 Fn3>
[[maybe_unused]] void destroyObjPattern2(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    *reinterpret_cast<be<u32>*>(self + Off0) = Vtbl0;
    *reinterpret_cast<be<u32>*>(self + Off1) = Vtbl1;
    *reinterpret_cast<be<u32>*>(self + Off2) = Vtbl2;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn3, self + Off3);
#else
    (void)Off3;
    (void)Fn3;
#endif
#if BOTW_GUEST_LAYOUT
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1, u32 Off2, u32 Fn2, u32 Arg2, u32 Off3, u32 Fn3,
          u32 Arg3, u32 Off4, u32 Fn4, u32 Arg4>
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
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1, u32 Off2, u32 Fn2, u32 Off3, u32 Fn3, u32 Arg3>
[[maybe_unused]] void destroyObjPattern5(u8* self, u32 flags) {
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

template <u32 Off0, u32 Fn0, u32 Off1, u32 Fn1, u32 Arg1>
[[maybe_unused]] void destroyObjPattern6(u8* self, u32 flags) {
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
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Vtbl1, u32 Off2, u32 Vtbl2, u32 Off3, u32 Fn3,
          u32 Off4, u32 Fn4, u32 Arg4, u32 Off5, u32 Fn5, u32 Arg5>
[[maybe_unused]] void destroyObjPattern7(u8* self, u32 flags) {
    if (self == nullptr)
        return;
    *reinterpret_cast<be<u32>*>(self + Off0) = Vtbl0;
    *reinterpret_cast<be<u32>*>(self + Off1) = Vtbl1;
    *reinterpret_cast<be<u32>*>(self + Off2) = Vtbl2;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(Fn3, self + Off3);
#else
    (void)Off3;
    (void)Fn3;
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

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1, u32 Arg1>
[[maybe_unused]] void destroyObjPattern8(u8* self, u32 flags) {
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

template <u32 Off0, u32 Vtbl0, u32 Off1, u32 Fn1>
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
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)flags;
#endif
}

} // namespace

BOTW_EXPORT(0x03b9d0b4, &destroyObjPattern0<0x00u, 0x03b9d004u>);
BOTW_EXPORT(0x03bc658c, &destroyObjPattern0<0x00u, 0x03bc654cu>);
BOTW_EXPORT(0x03bac52c,
            &destroyObjPattern1<0x17cu, 0x103c89d0u, 0x00u, 0x03bac45cu, 0xf0u, 0x03bd6eb8u, 2u>);
BOTW_EXPORT(0x03bbb110,
            &destroyObjPattern1<0x00u, 0x103cce48u, 0x00u, 0x03bbb0b4u, 0x28u, 0x030bb614u, 2u>);
BOTW_EXPORT(0x03bb82a4, &destroyObjPattern2<0x04u, 0x103cc968u, 0x14u, 0x103cc9a0u, 0x10u,
                                            0x103cc988u, 0x00u, 0x03bb80f8u>);
BOTW_EXPORT(0x03bbe610, &destroyObjPattern2<0x08u, 0x103cd3bcu, 0x50u, 0x103cd4c4u, 0x38u,
                                            0x103cd49cu, 0x00u, 0x03bbe54cu>);
BOTW_EXPORT(0x03ba7f10,
            &destroyObjPattern3<0x00u, 0x103c86b0u, 0x00u, 0x03ba7d24u, 0xc0u, 0x030bb614u, 2u,
                                0x84u, 0x030bb614u, 2u, 0x48u, 0x030bb614u, 2u>);
BOTW_EXPORT(
    0x03ba9588,
    &destroyObjPattern4<0x00u, 0x103c87d8u, 0x8cu, 0x03bd6eb8u, 2u, 0x48u, 0x030bb614u, 2u>);
BOTW_EXPORT(0x03bb1980, &destroyObjPattern5<0x00u, 0x103c8b88u, 0x00u, 0x03bb1884u, 0x00u,
                                            0x03bb18d4u, 0x2cu, 0x030bb79cu, 2u>);
BOTW_EXPORT(0x03bb4c8c, &destroyObjPattern6<0x00u, 0x03bb4c2cu, 0x10u, 0x030bb614u, 2u>);
BOTW_EXPORT(0x03bc1bf8,
            &destroyObjPattern7<0x08u, 0x103cd700u, 0x50u, 0x103cd808u, 0x38u, 0x103cd7e0u, 0x00u,
                                0x03bc1b94u, 0x130u, 0x030bb614u, 2u, 0x00u, 0x03bbe610u, 0u>);
BOTW_EXPORT(0x03bc4e34, &destroyObjPattern8<0x38u, 0x103cd9a8u, 0x50u, 0x03bc52d4u, 2u>);
BOTW_EXPORT(0x03bc9798, &destroyObjPattern9<0x00u, 0x103ce144u, 0x00u, 0x03bc972cu>);
