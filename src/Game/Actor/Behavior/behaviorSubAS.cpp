// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSubAS.h"

namespace uking::behavior {

void SubAS::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x029deebcu, this, &mEnterASName);
#endif
}

void SubAS::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x029deebcu, this, &mLeaveASName);
#endif
}

BOTW_EXPORT(0x029defe8, &SubAS::enter);
BOTW_EXPORT(0x029deff4, &SubAS::leave);

} // namespace uking::behavior
