// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetBattleNodeBasisSelfPosBattle.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct BattleNodeView {
    BOTW_PAD(0x00, 0x60);
    be<u16> mFlags;
};
BOTW_CHECK_OFFSET(BattleNodeView, mFlags, 0x60);
#endif
} // namespace

void SetBattleNodeBasisSelfPosBattle::enter() {
#if BOTW_GUEST_LAYOUT
    auto* node = botw::abi::call<BattleNodeView*>(0x037a4ed8u, mActor.raw());
    if (!node)
        return;
    const u32 mode = static_cast<u32>(*mModeParam);
    if (mode == 0u)
        node->mFlags = static_cast<u16>(static_cast<u16>(node->mFlags) | 0x000cu);
    else if (mode == 1u)
        node->mFlags = static_cast<u16>(static_cast<u16>(node->mFlags) | 0x0004u);
    else if (mode == 2u)
        node->mFlags = static_cast<u16>(static_cast<u16>(node->mFlags) | 0x0008u);
#endif
}

void SetBattleNodeBasisSelfPosBattle::leave() {
#if BOTW_GUEST_LAYOUT
    auto* node = botw::abi::call<BattleNodeView*>(0x037a4ed8u, mActor.raw());
    if (!node)
        return;
    const u32 mode = static_cast<u32>(*mModeParam);
    if (mode == 0u)
        node->mFlags = static_cast<u16>(static_cast<u16>(node->mFlags) & ~0x000cu);
    else if (mode == 1u)
        node->mFlags = static_cast<u16>(static_cast<u16>(node->mFlags) & ~0x0004u);
    else if (mode == 2u)
        node->mFlags = static_cast<u16>(static_cast<u16>(node->mFlags) & ~0x0008u);
#endif
}

BOTW_EXPORT(0x029d4300, &SetBattleNodeBasisSelfPosBattle::enter);
BOTW_EXPORT(0x029d4388, &SetBattleNodeBasisSelfPosBattle::leave);

} // namespace uking::behavior
