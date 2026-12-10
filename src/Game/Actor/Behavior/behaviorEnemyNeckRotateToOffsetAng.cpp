// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorEnemyNeckRotateToOffsetAng.h"

namespace uking::behavior {

void EnemyNeckRotateToOffsetAng::destroy(EnemyNeckRotateToOffsetAng* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029b99c0u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void EnemyNeckRotateToOffsetAng::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029b9a24u, this);
    getStaticParam(&mAngleXZ, "AngleXZ");
#endif
}

BOTW_EXPORT(0x029b9c80, &EnemyNeckRotateToOffsetAng::destroy);
BOTW_EXPORT(0x029b9ce4, &EnemyNeckRotateToOffsetAng::loadParams);

} // namespace uking::behavior
