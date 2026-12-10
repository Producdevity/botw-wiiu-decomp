// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGiantGuardWeakPoint.h"

namespace uking::behavior {

void GiantGuardWeakPoint::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x02023bc8u, &mGuardState);
#endif
}

BOTW_EXPORT(0x029be7f0, &GiantGuardWeakPoint::leave);

} // namespace uking::behavior
