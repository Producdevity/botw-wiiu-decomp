// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorHorseSwitchAttRideBehavior.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct AttentionActorView {
    BOTW_PAD(0x00, 0x3d0);
    gptr<void> mAttentionMgr;
};
BOTW_CHECK_OFFSET(AttentionActorView, mAttentionMgr, 0x3d0);
#endif
} // namespace

void HorseSwitchAttRideBehavior::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const AttentionActorView*>(static_cast<void*>(mActor));
    const u32 mgr = actor->mAttentionMgr.raw();
    if (mgr == 0u)
        return;
    botw::GuestCString ride_cs("Ride");
    botw::GuestLocal<sead::SafeString> ride_key(ride_cs.cstr());
    const u32 ride_client = botw::abi::call<u32>(0x03171cd8u, mgr, ride_key.ptr());
    if (ride_client == 0u)
        return;
    botw::GuestCString ride2_cs("Ride2");
    botw::GuestLocal<sead::SafeString> ride2_key(ride2_cs.cstr());
    const u32 ride2_client = botw::abi::call<u32>(0x03171cd8u, mgr, ride2_key.ptr());
    if (ride2_client == 0u)
        return;
    botw::abi::call<void>(0x031707d8u, ride_client);
    botw::abi::call<void>(0x031707ccu, ride2_client);
#endif
}

void HorseSwitchAttRideBehavior::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const AttentionActorView*>(static_cast<void*>(mActor));
    const u32 mgr = actor->mAttentionMgr.raw();
    if (mgr == 0u)
        return;
    botw::GuestCString ride_cs("Ride");
    botw::GuestLocal<sead::SafeString> ride_key(ride_cs.cstr());
    const u32 ride_client = botw::abi::call<u32>(0x03171cd8u, mgr, ride_key.ptr());
    if (ride_client == 0u)
        return;
    botw::GuestCString ride2_cs("Ride2");
    botw::GuestLocal<sead::SafeString> ride2_key(ride2_cs.cstr());
    const u32 ride2_client = botw::abi::call<u32>(0x03171cd8u, mgr, ride2_key.ptr());
    if (ride2_client == 0u)
        return;
    if (botw::abi::call<s32>(0x0316ff10u, ride2_client) != 0) {
        botw::abi::call<void>(0x031707d8u, ride2_client);
        botw::abi::call<void>(0x031707ccu, ride_client);
    }
#endif
}

BOTW_EXPORT(0x032dfc80, &HorseSwitchAttRideBehavior::enter);
BOTW_EXPORT(0x032dfd30, &HorseSwitchAttRideBehavior::leave);

} // namespace uking::behavior
