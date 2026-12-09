// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolemRoot.h"

#include <limits>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {} // namespace

void GolemRoot::leave_() {
    botw::abi::call<void>(0x02663abcu, this);
    botw::abi::call<void>(0x0294f828u, static_cast<ksys::act::Actor*>(mActor),
                          reinterpret_cast<u8*>(this) + 0x220u);
}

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

BOTW_EXPORT(0x02661618, &GolemRoot::leave_);
BOTW_EXPORT(0x02661650, &GolemRoot::loadParams_);
BOTW_EXPORT(0x02661d58, &aiHandlePendingChildChange);

} // namespace uking::ai
