// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSyncBodyASAndAnimalUnitAS.h"

namespace uking::behavior {

void SyncBodyASAndAnimalUnitAS::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x029e2234u, &mSyncData, this);
#endif
}

BOTW_EXPORT(0x029e25bc, &SyncBodyASAndAnimalUnitAS::loadParams);

} // namespace uking::behavior
