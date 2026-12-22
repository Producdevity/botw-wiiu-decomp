// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorEnemyNoticeMasqueradeFlagSetter.h"

namespace uking::behavior {

void EnemyNoticeMasqueradeFlagSetter::enter() {
#if BOTW_GUEST_LAYOUT
    if (static_cast<s32>(*mTiming) != 0)
        return;
    botw::abi::tail_call<void>(0x029b9fa4u, this, static_cast<u32>(*mFlagValue));
#endif
}

void EnemyNoticeMasqueradeFlagSetter::leave() {
#if BOTW_GUEST_LAYOUT
    if (static_cast<s32>(*mTiming) != 1)
        return;
    botw::abi::tail_call<void>(0x029b9fa4u, this, static_cast<u32>(*mFlagValue));
#endif
}

BOTW_EXPORT(0x029ba064, &EnemyNoticeMasqueradeFlagSetter::enter);
BOTW_EXPORT(0x029ba084, &EnemyNoticeMasqueradeFlagSetter::leave);

} // namespace uking::behavior
