// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyRecognizeTarget.h"

namespace uking::ai {

void EnemyRecognizeTarget::loadParams_() {
    botw::abi::call<void>(0x025e0b40u, this); // uking::ai::EnemyRecognizeTargetBase::loadParams_
    getStaticParam(&mSummonNum_s, "SummonNum");
    getStaticParam(&mSummonGrassHeight_s, "SummonGrassHeight");
    getStaticParam(&mSummonCheckDist_s, "SummonCheckDist");
    getMapUnitParam(&mEquipItem1_m, "EquipItem1");
    getMapUnitParam(&mEquipItem2_m, "EquipItem2");
}

BOTW_EXPORT(0x025de178, &EnemyRecognizeTarget::loadParams_);

} // namespace uking::ai
