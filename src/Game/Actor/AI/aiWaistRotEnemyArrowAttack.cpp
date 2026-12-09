// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWaistRotEnemyArrowAttack.h"

namespace uking::ai {

void WaistRotEnemyArrowAttack::loadParams_() {
    botw::abi::call<void>(0x02590840u, this); // base::loadParams_
    getStaticParam(&mRandomPredictFrame_s, "RandomPredictFrame");
}

BOTW_EXPORT(0x02963910, &WaistRotEnemyArrowAttack::loadParams_);

} // namespace uking::ai
