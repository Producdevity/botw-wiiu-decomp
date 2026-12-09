// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalRoam.h"

namespace uking::ai {

void AnimalRoam::loadParams_() {
    botw::abi::call<void>(0x024da454u, this); // uking::ai::AnimalRndMove::loadParams_
    getStaticParam(&mFinishChangeCount_s, "FinishChangeCount");
    getStaticParam(&mLimitRadius_s, "LimitRadius");
    getStaticParam(&mChangeWaitRate_s, "ChangeWaitRate");
    getStaticParam(&mFramesStuckOnTerrainAction_s, "FramesStuckOnTerrainAction");
    getStaticParam(&mIsSendGoalPos_s, "IsSendGoalPos");
    getStaticParam(&mCheckValidStartPos_s, "CheckValidStartPos");
    getStaticParam(&mCheckLOS_s, "CheckLOS");
}

BOTW_EXPORT(0x024db87c, &AnimalRoam::loadParams_);

} // namespace uking::ai
