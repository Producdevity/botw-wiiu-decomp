// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetCollisionImpulseScale.h"

namespace uking::behavior {

void SetCollisionImpulseScale::leave() {
#if BOTW_GUEST_LAYOUT
    if (auto* ctrl = botw::abi::call<void*>(0x037966a8u, static_cast<void*>(mActor)))
        botw::abi::call<void>(0x0344eb70u, ctrl, static_cast<f32>(mSavedScale));
#endif
}

BOTW_EXPORT(0x029d4b38, &SetCollisionImpulseScale::leave);

} // namespace uking::behavior
