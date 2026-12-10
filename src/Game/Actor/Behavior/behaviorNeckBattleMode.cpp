// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorNeckBattleMode.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct NeckCtrlView {
    BOTW_PAD(0x00, 0x60);
    be<u16> mFlags;
};
BOTW_CHECK_OFFSET(NeckCtrlView, mFlags, 0x60);
#endif
} // namespace

void NeckBattleMode::enter() {
#if BOTW_GUEST_LAYOUT
    if (auto* ctrl = botw::abi::call<NeckCtrlView*>(0x037a4ed8u, static_cast<void*>(mActor)))
        ctrl->mFlags = static_cast<u16>(static_cast<u16>(ctrl->mFlags) | 0x10u);
#endif
}

void NeckBattleMode::leave() {
#if BOTW_GUEST_LAYOUT
    if (auto* ctrl = botw::abi::call<NeckCtrlView*>(0x037a4ed8u, static_cast<void*>(mActor)))
        ctrl->mFlags = static_cast<u16>(static_cast<u16>(ctrl->mFlags) & ~0x10u);
#endif
}

BOTW_EXPORT(0x029c69d0, &NeckBattleMode::enter);
BOTW_EXPORT(0x029c6a0c, &NeckBattleMode::leave);

} // namespace uking::behavior
