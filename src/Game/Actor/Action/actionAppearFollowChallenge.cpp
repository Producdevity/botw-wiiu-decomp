// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAppearFollowChallenge.h"

namespace uking::action {

void AppearFollowChallenge::loadParams_() {
    getMapUnitParam(&mGimmickTimeLimit_m, "GimmickTimeLimit");
    getMapUnitParam(&mIsBillboard_m, "IsBillboard");
}

BOTW_EXPORT(0x020680ac, &AppearFollowChallenge::loadParams_);

} // namespace uking::action
