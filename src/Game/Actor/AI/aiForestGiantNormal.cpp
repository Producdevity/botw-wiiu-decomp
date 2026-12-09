// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiForestGiantNormal.h"

namespace uking::ai {

void ForestGiantNormal::loadParams_() {
    botw::abi::call<void>(0x025c6c6cu, this); // uking::ai::EnemyNormal::loadParams_
    getStaticParam(&mSleepingHearAwnRatio_s, "SleepingHearAwnRatio");
}

BOTW_EXPORT(0x02620d90, &ForestGiantNormal::loadParams_);

} // namespace uking::ai
