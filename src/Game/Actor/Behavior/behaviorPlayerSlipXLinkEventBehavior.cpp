// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorPlayerSlipXLinkEventBehavior.h"

namespace uking::behavior {

void PlayerSlipXLinkEventBehavior::enter() {
    mTimer0 = 0u;
    mTimer1 = 0u;
    mIsActive = 0;
}

BOTW_EXPORT(0x0334a4a0, &PlayerSlipXLinkEventBehavior::enter);

} // namespace uking::behavior
