// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetEnableResetToInitialState.h"

namespace uking::behavior {

void SetEnableResetToInitialState::enter() {
    mResetTime = 30.0f;
    mCurrentTime = 30.0f;
    mExtraTime = -1.0f;
}

BOTW_EXPORT(0x029d5220, &SetEnableResetToInitialState::enter);

} // namespace uking::behavior
