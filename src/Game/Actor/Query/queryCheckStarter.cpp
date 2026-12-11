// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckStarter.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct StarterActorView {
    BOTW_PAD(0x00, 0x04);
    sead::SafeString mActorName;
};
BOTW_CHECK_OFFSET(StarterActorView, mActorName, 0x04);

bool safeStringEquals(const sead::SafeString& lhs, const sead::SafeString& rhs, u8 nul) {
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    rhs.callAssureTermination();
    if (lhs.mStringTop.raw() == rhs.mStringTop.raw())
        return true;

    const char* a = lhs.cstr();
    const char* b = rhs.cstr();
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 c = static_cast<u8>(a[i]);
        if (c != static_cast<u8>(b[i]))
            return false;
        if (c == nul)
            return true;
    }
    return false;
}
#endif
} // namespace

s32 CheckStarter::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 evt_mgr = *botw::guest_to_host<be<u32>>(0x1046d3acu);
    const auto* starter = botw::abi::call<const StarterActorView*>(0x031ca504u, evt_mgr, 0u);
    if (!starter)
        return 0;

    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
    if (!safeStringEquals(mActorName, starter->mActorName, nul))
        return 0;

    if (static_cast<u8>(mUniqueName.cstr()[0]) == nul)
        return 1;

    if (!botw::abi::call<const char*>(0x0379a190u, starter))
        return 0;

    const char* unique_cstr = botw::abi::call<const char*>(0x0379a190u, starter);
    botw::GuestLocal<sead::SafeString> unique_name(unique_cstr);
    return safeStringEquals(mUniqueName, *unique_name, nul) ? 1 : 0;
#else
    return 0;
#endif
}

void CheckStarter::loadParams() {
    getDynamicParam(&mActorName, "ActorName");
    getDynamicParam(&mUniqueName, "UniqueName");
}

void CheckStarter::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "ActorName");
    loadString(arg.param_accessor, "UniqueName");
}

BOTW_EXPORT(0x02a7aacc, &CheckStarter::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a7acd8, void (CheckStarter::*)(const evfl::QueryArg&),
                     &CheckStarter::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a7ad60, void (CheckStarter::*)(), &CheckStarter::loadParams);

} // namespace uking::query
