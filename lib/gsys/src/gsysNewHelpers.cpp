// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace gsys {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kOperatorNewAddr = 0x0308e578u;
#endif

template <u32 Size> [[maybe_unused]] u8* allocIfNull(u8* self) {
#if BOTW_GUEST_LAYOUT
    if (self == nullptr)
        self = botw::abi::call<u8*>(kOperatorNewAddr, Size);
    return self;
#else
    (void)Size;
    return self;
#endif
}

template <u32 Size, u32 WordVal> [[maybe_unused]] u8* allocAndSetWord(u8* self) {
#if BOTW_GUEST_LAYOUT
    if (self == nullptr)
        self = botw::abi::call<u8*>(kOperatorNewAddr, Size);
    if (self != nullptr)
        *reinterpret_cast<be<u32>*>(self) = WordVal;
    return self;
#else
    (void)Size;
    if (self != nullptr)
        *reinterpret_cast<be<u32>*>(self) = WordVal;
    return self;
#endif
}

template <u32 Size, u32 BaseCtorAddr, u32 VtblOff, u32 VtblAddr>
[[maybe_unused]] u8* allocBaseAndSetVtbl(u8* self) {
#if BOTW_GUEST_LAYOUT
    if (self == nullptr)
        self = botw::abi::call<u8*>(kOperatorNewAddr, Size);
    if (self != nullptr) {
        botw::abi::call<void>(BaseCtorAddr, self);
        *reinterpret_cast<be<u32>*>(self + VtblOff) = VtblAddr;
    }
    return self;
#else
    (void)Size;
    (void)BaseCtorAddr;
    if (self != nullptr)
        *reinterpret_cast<be<u32>*>(self + VtblOff) = VtblAddr;
    return self;
#endif
}

template <u32 Size, u32 ArgOff, u32 VtblOff, u32 VtblAddr>
[[maybe_unused]] u8* allocAndSetArgVtbl(u8* self, u32 arg) {
#if BOTW_GUEST_LAYOUT
    if (self == nullptr)
        self = botw::abi::call<u8*>(kOperatorNewAddr, Size);
    if (self != nullptr) {
        *reinterpret_cast<be<u32>*>(self + ArgOff) = arg;
        *reinterpret_cast<be<u32>*>(self + VtblOff) = VtblAddr;
    }
    return self;
#else
    (void)Size;
    if (self != nullptr) {
        *reinterpret_cast<be<u32>*>(self + ArgOff) = arg;
        *reinterpret_cast<be<u32>*>(self + VtblOff) = VtblAddr;
    }
    return self;
#endif
}

} // namespace

BOTW_EXPORT(0x0204dfa4, &allocIfNull<48u>);
BOTW_EXPORT(0x0205402c, &allocIfNull<48u>);
BOTW_EXPORT(0x02064d18, &allocIfNull<48u>);
BOTW_EXPORT(0x020ae1ec, &allocIfNull<48u>);
BOTW_EXPORT(0x0249ad0c, &allocIfNull<48u>);
BOTW_EXPORT(0x029f4948, &allocIfNull<48u>);
BOTW_EXPORT(0x02a13c1c, &allocIfNull<48u>);
BOTW_EXPORT(0x02bc345c, &allocIfNull<48u>);
BOTW_EXPORT(0x02d77fac, &allocIfNull<48u>);
BOTW_EXPORT(0x02ec2044, &allocIfNull<8u>);
BOTW_EXPORT(0x02f04e20, &allocIfNull<8u>);
BOTW_EXPORT(0x033344d8, &allocIfNull<48u>);
BOTW_EXPORT(0x033c19e4, &allocIfNull<48u>);
BOTW_EXPORT(0x033d2ee8, &allocIfNull<48u>);
BOTW_EXPORT(0x03564fb8, &allocIfNull<8u>);
BOTW_EXPORT(0x0356a1ac, &allocIfNull<8u>);
BOTW_EXPORT(0x035ad934, &allocIfNull<48u>);
BOTW_EXPORT(0x035bc4dc, &allocIfNull<8u>);
BOTW_EXPORT(0x035bc7dc, &allocIfNull<48u>);
BOTW_EXPORT(0x035c1e08, &allocIfNull<8u>);
BOTW_EXPORT(0x038794d4, &allocIfNull<48u>);
BOTW_EXPORT(0x03910934, &allocIfNull<8u>);
BOTW_EXPORT(0x03923790, &allocIfNull<8u>);
BOTW_EXPORT(0x039d2090, &allocIfNull<64u>);
BOTW_EXPORT(0x039e16fc, &allocIfNull<48u>);
BOTW_EXPORT(0x039e1728, &allocIfNull<64u>);
BOTW_EXPORT(0x03a0e638, &allocIfNull<8u>);
BOTW_EXPORT(0x03a42f1c, &allocAndSetWord<4u, 0u>);
BOTW_EXPORT(0x03a1a578, &allocAndSetWord<20u, 0x103591acu>);
BOTW_EXPORT(0x039bb58c, &allocBaseAndSetVtbl<16u, 0x03acfe58u, 0x08u, 0x1034d610u>);
BOTW_EXPORT(0x039bb674, &allocBaseAndSetVtbl<16u, 0x03acfe58u, 0x08u, 0x1034d6a0u>);
BOTW_EXPORT(0x039bb840, &allocBaseAndSetVtbl<16u, 0x03acfe58u, 0x08u, 0x1034d7c0u>);
BOTW_EXPORT(0x039bb978, &allocBaseAndSetVtbl<28u, 0x03acfe58u, 0x08u, 0x1034d850u>);
BOTW_EXPORT(0x039a2104, &allocAndSetArgVtbl<8u, 0u, 4u, 0x10263910u>);
BOTW_EXPORT(0x039ad438, &allocAndSetArgVtbl<8u, 0u, 4u, 0x10263910u>);
BOTW_EXPORT(0x039bac54, &allocAndSetArgVtbl<8u, 0u, 4u, 0x10263910u>);
BOTW_EXPORT(0x039c84e4, &allocAndSetArgVtbl<8u, 0u, 4u, 0x10263910u>);
BOTW_EXPORT(0x039faa18, &allocAndSetArgVtbl<8u, 0u, 4u, 0x10263910u>);
BOTW_EXPORT(0x03a3e184, &allocAndSetArgVtbl<8u, 4u, 0u, 0x1035d86cu>);

} // namespace gsys
