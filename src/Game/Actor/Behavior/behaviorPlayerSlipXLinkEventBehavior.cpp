// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorPlayerSlipXLinkEventBehavior.h"

namespace uking::behavior {

void PlayerSlipXLinkEventBehavior::enter() {
    mTimer0 = 0u;
    mTimer1 = 0u;
    mIsActive = 0;
}

BOTW_EXPORT(0x0334a4a0, &PlayerSlipXLinkEventBehavior::enter);

void PlayerSlipXLinkEventBehavior::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0383eb84u, mActor.raw(), 27u, 0u, 0.0f);
    botw::abi::call<void>(0x0383eb84u, mActor.raw(), 28u, 0u, 0.0f);
#endif
}

BOTW_EXPORT(0x0334a780, &PlayerSlipXLinkEventBehavior::leave);

} // namespace uking::behavior
