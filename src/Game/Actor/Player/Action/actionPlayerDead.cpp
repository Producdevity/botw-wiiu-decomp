// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDead.h"

namespace uking::action {

void PlayerDead::loadParams_() { getStaticParam(&mRagdollChangeTime_s, "RagdollChangeTime"); }

BOTW_EXPORT(0x02c79f0c, &PlayerDead::loadParams_);

} // namespace uking::action
