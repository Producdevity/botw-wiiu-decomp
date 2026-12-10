// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorLowCeilingController.h"

namespace uking::behavior {

bool LowCeilingController::init_(sead::Heap*) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c4b4cu, this);
#endif
    return true;
}

void LowCeilingController::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x029c4bc8u, this, 0);
#endif
}

void LowCeilingController::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x029c4bc8u, this, 0);
#endif
}

BOTW_EXPORT(0x029c4ba4, &LowCeilingController::init_);
BOTW_EXPORT(0x029c4c5c, &LowCeilingController::enter);
BOTW_EXPORT(0x029c4e74, &LowCeilingController::leave);

} // namespace uking::behavior
