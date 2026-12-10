// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorCanRideAnimalTerror.h"

namespace uking::behavior {

void CanRideAnimalTerror::destroy(CanRideAnimalTerror* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x0332cd24u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void CanRideAnimalTerror::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0332ced8u, this);
    mTimer0 = -1.0f;
    mTimer1 = -1.0f;
    mTimer2 = -1.0f;
#endif
}

void CanRideAnimalTerror::calc() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0332cf9cu, this);
    botw::abi::call<void>(0x029b2d40u, this);
#endif
}

void CanRideAnimalTerror::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0332d00cu, this);
    getStaticParam(&mLevelForRiddenPlayer, "LevelForRiddenPlayer");
#endif
}

bool CanRideAnimalTerror::updateForPreDelete() {
#if BOTW_GUEST_LAYOUT
    if (auto* emitter = static_cast<void*>(mTerrorEmitter)) {
        if (botw::abi::call<s32>(0x03485c18u, emitter) != 0)
            return false;
    }
#endif
    return true;
}

BOTW_EXPORT(0x029b2ca8, &CanRideAnimalTerror::destroy);
BOTW_EXPORT(0x029b2d00, &CanRideAnimalTerror::enter);
BOTW_EXPORT(0x029b2f4c, &CanRideAnimalTerror::calc);
BOTW_EXPORT(0x029b2f84, &CanRideAnimalTerror::loadParams);
BOTW_EXPORT(0x029b3028, &CanRideAnimalTerror::updateForPreDelete);

} // namespace uking::behavior
