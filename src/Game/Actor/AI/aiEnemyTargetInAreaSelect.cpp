// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyTargetInAreaSelect.h"

namespace uking::ai {

void EnemyTargetInAreaSelect::loadParams_() {
    botw::abi::call<void>(0x02922440u, this); // base::loadParams_
    getStaticParam(&mLengthXZ_s, "LengthXZ");
    getStaticParam(&mLengthMaxY_s, "LengthMaxY");
    getStaticParam(&mLengthMinY_s, "LengthMinY");
    getStaticParam(&mCentOffset_s, "CentOffset");
}

BOTW_EXPORT(0x025f9430, &EnemyTargetInAreaSelect::loadParams_);

} // namespace uking::ai
