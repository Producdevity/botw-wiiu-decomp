// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace agl {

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

template <u32 Size, u32 VtblAddr> [[maybe_unused]] u8* allocAndSetVtbl(u8* self) {
#if BOTW_GUEST_LAYOUT
    if (self == nullptr)
        self = botw::abi::call<u8*>(kOperatorNewAddr, Size);
    if (self != nullptr)
        *reinterpret_cast<be<u32>*>(self) = VtblAddr;
    return self;
#else
    (void)Size;
    if (self != nullptr)
        *reinterpret_cast<be<u32>*>(self) = VtblAddr;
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

template <u32 Size, u32 VtblAddr> [[maybe_unused]] u8* allocAndSetArgVtbl(u8* self, u32 arg) {
#if BOTW_GUEST_LAYOUT
    if (self == nullptr)
        self = botw::abi::call<u8*>(kOperatorNewAddr, Size);
    if (self != nullptr) {
        *reinterpret_cast<be<u32>*>(self) = arg;
        *reinterpret_cast<be<u32>*>(self + 4u) = VtblAddr;
    }
    return self;
#else
    (void)Size;
    if (self != nullptr) {
        *reinterpret_cast<be<u32>*>(self) = arg;
        *reinterpret_cast<be<u32>*>(self + 4u) = VtblAddr;
    }
    return self;
#endif
}

} // namespace

BOTW_EXPORT(0x0314f230, &allocIfNull<16u>);
BOTW_EXPORT(0x035c1e34, &allocIfNull<16u>);
BOTW_EXPORT(0x035d3e00, &allocIfNull<16u>);
BOTW_EXPORT(0x0361953c, &allocIfNull<16u>);
BOTW_EXPORT(0x0361c564, &allocIfNull<12u>);
BOTW_EXPORT(0x036706d0, &allocIfNull<12u>);
BOTW_EXPORT(0x03693004, &allocIfNull<16u>);
BOTW_EXPORT(0x036b798c, &allocIfNull<16u>);
BOTW_EXPORT(0x036bdecc, &allocIfNull<12u>);
BOTW_EXPORT(0x036bdef8, &allocIfNull<16u>);
BOTW_EXPORT(0x036cecc4, &allocIfNull<16u>);
BOTW_EXPORT(0x037c9f74, &allocIfNull<12u>);
BOTW_EXPORT(0x03809378, &allocIfNull<12u>);
BOTW_EXPORT(0x038597a4, &allocIfNull<12u>);
BOTW_EXPORT(0x0388e568, &allocIfNull<12u>);
BOTW_EXPORT(0x038a64c4, &allocIfNull<12u>);
BOTW_EXPORT(0x038d979c, &allocIfNull<12u>);
BOTW_EXPORT(0x038edd2c, &allocIfNull<12u>);
BOTW_EXPORT(0x0392382c, &allocIfNull<12u>);
BOTW_EXPORT(0x039814e0, &allocIfNull<16u>);
BOTW_EXPORT(0x03a64058, &allocIfNull<16u>);
BOTW_EXPORT(0x03a64084, &allocIfNull<64u>);
BOTW_EXPORT(0x03a66970, &allocIfNull<16u>);
BOTW_EXPORT(0x03aa5108, &allocIfNull<16u>);
BOTW_EXPORT(0x03abbdf4, &allocIfNull<16u>);
BOTW_EXPORT(0x03ac2724, &allocIfNull<16u>);
BOTW_EXPORT(0x03aea590, &allocIfNull<8u>);
BOTW_EXPORT(0x03b11080, &allocIfNull<12u>);
BOTW_EXPORT(0x03b14da4, &allocIfNull<12u>);
BOTW_EXPORT(0x03b1d70c, &allocIfNull<16u>);
BOTW_EXPORT(0x03b1d75c, &allocIfNull<64u>);
BOTW_EXPORT(0x03b226dc, &allocIfNull<8u>);
BOTW_EXPORT(0x03b22708, &allocIfNull<16u>);
BOTW_EXPORT(0x03b27054, &allocIfNull<12u>);
BOTW_EXPORT(0x03acd740, &allocAndSetVtbl<4u, 0x1036b344u>);
BOTW_EXPORT(0x03a72958, &allocBaseAndSetVtbl<16u, 0x03acfe58u, 0x08u, 0x10361278u>);
BOTW_EXPORT(0x03adb91c, &allocBaseAndSetVtbl<28u, 0x03a4d9f4u, 0x18u, 0x1036cba8u>);
BOTW_EXPORT(0x03ade818, &allocBaseAndSetVtbl<28u, 0x03a4d9f4u, 0x18u, 0x1036cf94u>);
BOTW_EXPORT(0x03b293d8, &allocBaseAndSetVtbl<28u, 0x03a4d9f4u, 0x18u, 0x10372c08u>);
BOTW_EXPORT(0x03a5bbdc, &allocAndSetArgVtbl<8u, 0x10263910u>);
BOTW_EXPORT(0x03a71f74, &allocAndSetArgVtbl<8u, 0x10263910u>);
BOTW_EXPORT(0x03a8fa78, &allocAndSetArgVtbl<8u, 0x10263910u>);

} // namespace agl
