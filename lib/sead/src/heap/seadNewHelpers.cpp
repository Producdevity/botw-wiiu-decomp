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

BOTW_EXPORT(0x020160fc, &allocIfNull<12u>);
BOTW_EXPORT(0x020214a4, &allocIfNull<12u>);
BOTW_EXPORT(0x0204defc, &allocIfNull<12u>);
BOTW_EXPORT(0x02057714, &allocIfNull<12u>);
BOTW_EXPORT(0x020649a8, &allocIfNull<12u>);
BOTW_EXPORT(0x020ae060, &allocIfNull<12u>);
BOTW_EXPORT(0x020b085c, &allocIfNull<12u>);
BOTW_EXPORT(0x02a13bf0, &allocIfNull<12u>);
BOTW_EXPORT(0x02af7ec0, &allocIfNull<12u>);
BOTW_EXPORT(0x02dbd978, &allocIfNull<12u>);
BOTW_EXPORT(0x02e2b704, &allocIfNull<12u>);
BOTW_EXPORT(0x02eac004, &allocIfNull<12u>);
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
BOTW_EXPORT(0x030fe6b0, &allocIfNull<12u>);
BOTW_EXPORT(0x0313c924, &allocIfNull<12u>);
BOTW_EXPORT(0x0314f1dc, &allocIfNull<12u>);
BOTW_EXPORT(0x031b553c, &allocIfNull<12u>);
BOTW_EXPORT(0x032ae754, &allocIfNull<12u>);
BOTW_EXPORT(0x032f09b4, &allocIfNull<12u>);
BOTW_EXPORT(0x032f8c34, &allocIfNull<12u>);
BOTW_EXPORT(0x0330d24c, &allocIfNull<12u>);
BOTW_EXPORT(0x03319ddc, &allocIfNull<12u>);
BOTW_EXPORT(0x03332860, &allocIfNull<12u>);
BOTW_EXPORT(0x03338368, &allocIfNull<12u>);
BOTW_EXPORT(0x0333ad08, &allocIfNull<12u>);
BOTW_EXPORT(0x033588dc, &allocIfNull<12u>);
BOTW_EXPORT(0x033693e4, &allocIfNull<12u>);
BOTW_EXPORT(0x0338b830, &allocIfNull<12u>);
BOTW_EXPORT(0x033fda90, &allocIfNull<12u>);
BOTW_EXPORT(0x03454b74, &allocIfNull<12u>);
BOTW_EXPORT(0x03469bc8, &allocIfNull<12u>);
BOTW_EXPORT(0x035716c4, &allocIfNull<12u>);
BOTW_EXPORT(0x035bc578, &allocIfNull<12u>);
BOTW_EXPORT(0x035cf200, &allocIfNull<12u>);

} // namespace sead
