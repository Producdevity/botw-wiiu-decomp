// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPlayerEquip.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct PlayerVtableView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(PlayerVtableView, mVtable, 0xe8);
#endif
} // namespace

s32 CheckPlayerEquip::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x10463f38u);
    auto* player = botw::abi::call<PlayerVtableView*>(0x02d497c4u, botw::guest_to_host<void>(mgr));
    if (!player)
        return 0;
    const u32 type = static_cast<u32>(static_cast<s32>(*mPlayerEquipType));
    u32 slot = 0u;
    if (type == 0u)
        slot = 0x864u / 4u;
    else if (type == 1u)
        slot = 0x86cu / 4u;
    else if (type == 2u)
        slot = 0x874u / 4u;
    else
        return 0;
    const u32 fn = static_cast<u32>(player->mVtable[slot]);
    return botw::abi::call<void*>(fn, player) != nullptr ? 1 : 0;
#else
    return 0;
#endif
}

void CheckPlayerEquip::loadParams() { getDynamicParam(&mPlayerEquipType, "PlayerEquipType"); }

void CheckPlayerEquip::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "PlayerEquipType");
}

BOTW_EXPORT(0x02a6c7e8, &CheckPlayerEquip::doQuery);

BOTW_EXPORT_OVERLOAD(0x02a6c8b8, void (CheckPlayerEquip::*)(const evfl::QueryArg&),
                     &CheckPlayerEquip::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a6c8fc, void (CheckPlayerEquip::*)(), &CheckPlayerEquip::loadParams);

} // namespace uking::query
