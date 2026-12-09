// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGuidedMove.h"

namespace uking::action {

void PlayerGuidedMove::loadParams_() {
    getStaticParam(&mDecSpdDist_s, "DecSpdDist");
    getDynamicParam(&mStickValue_d, "StickValue");
    getStaticParam(&mForceTurnDist_s, "ForceTurnDist");
}

BOTW_EXPORT(0x02c81090, &PlayerGuidedMove::loadParams_);

} // namespace uking::action
