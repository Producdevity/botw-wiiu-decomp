// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPlayerWeaponFired.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct PlayerSubView {
    gptr<const be<u32>> mVtable;
};

struct PlayerMgrView {
    BOTW_PAD(0x00, 0x90);
    gptr<PlayerSubView> mSub90;
};
BOTW_CHECK_OFFSET(PlayerMgrView, mSub90, 0x90);

struct PlayerActorView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(PlayerActorView, mVtable, 0xe8);

struct WeaponFireView {
    BOTW_PAD(0x00, 0x08);
    be<u32> mFlags;
    BOTW_PAD(0x0c, 0x7c);
    u8 mFireState;
};
BOTW_CHECK_OFFSET(WeaponFireView, mFlags, 0x08);
BOTW_CHECK_OFFSET(WeaponFireView, mFireState, 0x88);
#endif
} // namespace

s32 CheckPlayerWeaponFired::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto mgr = *botw::guest_to_host<const gptr<PlayerMgrView>>(0x1046cd00u);
    auto* sub = static_cast<PlayerSubView*>(mgr->mSub90);
    const u32 get_player = static_cast<u32>(sub->mVtable[0x54 / 4]);
    auto* player = botw::abi::call<PlayerActorView*>(get_player, sub);
    if (!player)
        return 0;
    const u32 get_weapon = static_cast<u32>(player->mVtable[0x30c / 4]);
    auto* weapon = botw::abi::call<WeaponFireView*>(get_weapon, player);
    if (!weapon)
        return 0;
    const u32 check_type = static_cast<u32>(*mCheckFireType);
    if (check_type < 2u)
        return weapon->mFireState == 2u ? 1 : 0;
    if (check_type == 2u) {
        if (weapon->mFireState == 2u && (static_cast<u32>(weapon->mFlags) & 0x00100000u) != 0u)
            return 1;
    }
    return 0;
#else
    return 0;
#endif
}

void CheckPlayerWeaponFired::loadParams() { getDynamicParam(&mCheckFireType, "CheckFireType"); }

void CheckPlayerWeaponFired::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "CheckFireType");
}

BOTW_EXPORT(0x02a72d70, &CheckPlayerWeaponFired::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a72e28, void (CheckPlayerWeaponFired::*)(const evfl::QueryArg&),
                     &CheckPlayerWeaponFired::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a72e6c, void (CheckPlayerWeaponFired::*)(),
                     &CheckPlayerWeaponFired::loadParams);

} // namespace uking::query
