// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGanonBeastFirstMessage.h"

namespace uking::behavior {

void GanonBeastFirstMessage::leave() {
    const u8 active = mIsActive;
    if (*mResetOnLeaveParam != 0) {
        if (static_cast<s32>(mState) >= 2)
            mState = 5;
    }
    if (active == 0)
        return;
    if (static_cast<s32>(mState) > 4)
        return;
    *mMessageCounter = static_cast<s32>(*mMessageCounter) - 1;
    mIsActive = 0;
}

BOTW_EXPORT(0x029bcac0, &GanonBeastFirstMessage::leave);

} // namespace uking::behavior
