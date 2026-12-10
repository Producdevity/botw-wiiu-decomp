// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorDisableBoneController.h"

namespace uking::behavior {

void DisableBoneController::calc() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x02950880u, static_cast<void*>(mActor));
#endif
}

BOTW_EXPORT(0x029b6148, &DisableBoneController::calc);

} // namespace uking::behavior
