// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace sead {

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

template <u32 Size, u32 VtblAddr> [[maybe_unused]] u8* allocAndSetVtbl(u8* self) {
    return allocAndSetWord<Size, VtblAddr>(self);
}

} // namespace

BOTW_EXPORT(0x030c2d68, &allocIfNull<12u>);
BOTW_EXPORT(0x030ae334, &allocAndSetWord<4u, 0u>);
BOTW_EXPORT(0x030cb634, &allocAndSetWord<4u, 0u>);
BOTW_EXPORT(0x030cbe50, &allocAndSetWord<4u, 0u>);
BOTW_EXPORT(0x030a2ca8, &allocAndSetVtbl<1308u, 0x10260928u>);
BOTW_EXPORT(0x030a3810, &allocAndSetVtbl<1312u, 0x10260a08u>);
BOTW_EXPORT(0x030a5024, &allocAndSetVtbl<4u, 0x10260c2cu>);
BOTW_EXPORT(0x030b70a8, &allocAndSetVtbl<4u, 0x1027a58cu>);
BOTW_EXPORT(0x030da474, &allocAndSetVtbl<4u, 0x1027cb34u>);
BOTW_EXPORT(0x030db9dc, &allocAndSetVtbl<304u, 0x1027cf3cu>);

} // namespace sead
