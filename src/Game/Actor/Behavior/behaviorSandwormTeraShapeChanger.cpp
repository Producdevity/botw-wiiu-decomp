// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSandwormTeraShapeChanger.h"

namespace uking::behavior {

void SandwormTeraShapeChanger::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x029d1fe8u, this, static_cast<s32>(*mEnterShapeIdx), 1);
#endif
}

void SandwormTeraShapeChanger::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x029d1fe8u, this, static_cast<s32>(*mLeaveShapeIdx), 0);
#endif
}

BOTW_EXPORT(0x029d21cc, &SandwormTeraShapeChanger::enter);
BOTW_EXPORT(0x029d21e0, &SandwormTeraShapeChanger::leave);

} // namespace uking::behavior
