// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolemRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GolemRoot::loadParams_() {
    botw::abi::call<void>(0x02663b64u, this); // uking::ai::GolemRootBase::loadParams_
    getStaticParam(&mClimbFinishTime_s, "ClimbFinishTime");
    getStaticParam(&mStandContactHeight_s, "StandContactHeight");
    getStaticParam(&mIsBreakContactTree_s, "IsBreakContactTree");
    getMapUnitParam(&mGolemWeakPointLocation_m, "GolemWeakPointLocation");
    getMapUnitParam(&mGolemSleepType_m, "GolemSleepType");
    getMapUnitParam(&mGolemWeakPointActor_m, "GolemWeakPointActor");
    getAITreeVariable(&mGolemClimbedTime_a, "GolemClimbedTime");
}

BOTW_EXPORT(0x02661650, &GolemRoot::loadParams_);

BOTW_EXPORT(0x02661d58, &aiHandlePendingChildChange);

} // namespace uking::ai
