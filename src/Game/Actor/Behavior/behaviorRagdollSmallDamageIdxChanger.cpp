// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorRagdollSmallDamageIdxChanger.h"

namespace uking::behavior {

void RagdollSmallDamageIdxChanger::enter() {
#if BOTW_GUEST_LAYOUT
    mApplied = 0;
    botw::abi::tail_call<void>(0x029cff60u, this);
#endif
}

BOTW_EXPORT(0x029d001c, &RagdollSmallDamageIdxChanger::enter);

} // namespace uking::behavior
