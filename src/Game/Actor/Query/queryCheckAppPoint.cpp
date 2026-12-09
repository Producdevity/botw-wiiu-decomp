// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckAppPoint.h"

namespace uking::query {

s32 CheckAppPoint::doQuery() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> key1(sead::SafeString::fromGuestAddr(0x1018b1bcu));
    s32 reach = botw::abi::call<s32>(0x02e1c400u, key1.ptr(), 0);
    botw::GuestLocal<sead::SafeString> key2(sead::SafeString::fromGuestAddr(0x1018b1d8u));
    s32 use = botw::abi::call<s32>(0x02e1c400u, key2.ptr(), 0);
    return (reach - use) > 1 ? 1 : 0;
#else
    return 0;
#endif
}

void CheckAppPoint::loadParams() {}

void CheckAppPoint::loadParams(const evfl::QueryArg&) {}

BOTW_EXPORT(0x02a4b414, &CheckAppPoint::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a4b4b0, void (CheckAppPoint::*)(), &CheckAppPoint::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a4b4b4, void (CheckAppPoint::*)(const evfl::QueryArg&),
                     &CheckAppPoint::loadParams);

} // namespace uking::query
