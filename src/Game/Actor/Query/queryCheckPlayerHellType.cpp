// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPlayerHellType.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct PlayerHellTypeView {
    BOTW_PAD(0x00, 0x908);
    be<u32> mHellType;
};
BOTW_CHECK_OFFSET(PlayerHellTypeView, mHellType, 0x908);
#endif
} // namespace

s32 CheckPlayerHellType::doQuery() {
#if BOTW_GUEST_LAYOUT
    void* mgr = *botw::guest_to_host<gptr<void>>(0x10463f38u);
    const auto* player = botw::abi::call<const PlayerHellTypeView*>(0x02d497c4u, mgr);
    if (!player)
        return 0;
    return static_cast<u32>(player->mHellType) ==
                   static_cast<u32>(static_cast<s32>(*mPlayerHellType))
               ? 1
               : 0;
#else
    return 0;
#endif
}

void CheckPlayerHellType::loadParams() { getDynamicParam(&mPlayerHellType, "PlayerHellType"); }

void CheckPlayerHellType::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "PlayerHellType");
}

BOTW_EXPORT(0x02a6df38, &CheckPlayerHellType::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a6dfa4, void (CheckPlayerHellType::*)(const evfl::QueryArg&),
                     &CheckPlayerHellType::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a6dfe8, void (CheckPlayerHellType::*)(), &CheckPlayerHellType::loadParams);

} // namespace uking::query
