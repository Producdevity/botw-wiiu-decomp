// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetChallengeIcon.h"

namespace uking::action {

void SetChallengeIcon::loadParams_() { getDynamicParam(&mChallengeName_d, "ChallengeName"); }

BOTW_EXPORT(0x0239edcc, &SetChallengeIcon::loadParams_);

} // namespace uking::action
