// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLargeCannonAttackRoot.h"

namespace uking::ai {

void LargeCannonAttackRoot::loadParams_() { getStaticParam(&mAttackWaitTime_s, "AttackWaitTime"); }

BOTW_EXPORT(0x02714cf8, &LargeCannonAttackRoot::loadParams_);

} // namespace uking::ai
