// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorElevatorBaseEmitPassingSe.h"

namespace uking::behavior {

void ElevatorBaseEmitPassingSe::enter() {
#if BOTW_GUEST_LAYOUT
    mIsPassing = botw::abi::call<u8>(0x029b7948u, this);
#endif
}

BOTW_EXPORT(0x029b7a9c, &ElevatorBaseEmitPassingSe::enter);

} // namespace uking::behavior
