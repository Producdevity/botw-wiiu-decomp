// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorEnemyFrontNeckRotate.h"

namespace uking::behavior {

void EnemyFrontNeckRotate::destroy(EnemyFrontNeckRotate* self, u32 flags) {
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

void EnemyFrontNeckRotate::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029b9a24u, this);
    getStaticParam(&mFrontAngleXZ, "FrontAngleXZ");
#endif
}

BOTW_EXPORT(0x029b90a4, &EnemyFrontNeckRotate::destroy);
BOTW_EXPORT(0x029b9108, &EnemyFrontNeckRotate::loadParams);

} // namespace uking::behavior
