// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys::act {

namespace {

#if BOTW_GUEST_LAYOUT
bool equalsGuestLiteral(const sead::SafeString& str, u32 lit_addr) {
    botw::GuestLocal<sead::SafeString> lit(sead::SafeString::fromGuestAddr(lit_addr));
    str.callAssureTermination();
    str.callAssureTermination();
    const char* a = str.mStringTop.get();
    lit->callAssureTermination();
    const char* b = lit->mStringTop.get();
    if (a == b)
        return true;
    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
    for (u32 i = 0; i <= 0x80000u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}
#endif

} // namespace

bool isAirOctaPlatform(const sead::SafeString& name) {
#if BOTW_GUEST_LAYOUT
    if (equalsGuestLiteral(name, 0x102b9858u))
        return true;
    if (equalsGuestLiteral(name, 0x102b9870u))
        return true;
    if (equalsGuestLiteral(name, 0x102b988cu))
        return true;
    if (equalsGuestLiteral(name, 0x102b98acu))
        return true;
    return false;
#else
    (void)name;
    return false;
#endif
}

bool isAirOctaWoodPlatformDlc(const sead::SafeString& name) {
#if BOTW_GUEST_LAYOUT
    if (equalsGuestLiteral(name, 0x102b98f0u))
        return true;
    if (equalsGuestLiteral(name, 0x102b98ccu))
        return true;
    return false;
#else
    (void)name;
    return false;
#endif
}

BOTW_EXPORT(0x033989dc, &isAirOctaPlatform);
BOTW_EXPORT(0x03398c58, &isAirOctaWoodPlatformDlc);

} // namespace ksys::act
