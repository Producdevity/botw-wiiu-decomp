// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorRequestEventResident.h"

namespace uking::behavior {

void RequestEventResident::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x02b27174u, &mEventHandle);
#endif
}

BOTW_EXPORT(0x029d0990, &RequestEventResident::leave);

} // namespace uking::behavior
