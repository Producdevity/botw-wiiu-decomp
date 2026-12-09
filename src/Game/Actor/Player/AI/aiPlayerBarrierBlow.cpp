// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerBarrierBlow.h"

namespace uking::ai {

void PlayerBarrierBlow::loadParams_() { getStaticParam(&mBlowRagdollTime_s, "BlowRagdollTime"); }

BOTW_EXPORT(0x02d001c4, &PlayerBarrierBlow::loadParams_);

} // namespace uking::ai
