// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCAvoid.h"

namespace uking::ai {

void NPCAvoid::loadParams_() {
    getStaticParam(&mTargetTerrorLevel_s, "TargetTerrorLevel");
    getStaticParam(&mReleaseCrouchTime_s, "ReleaseCrouchTime");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mTerrorLayer_d, "TerrorLayer");
    getDynamicParam(&mIsReturnFromDemo_d, "IsReturnFromDemo");
    getDynamicParam(&mIsNeedUnEquipWeapon_d, "IsNeedUnEquipWeapon");
    getDynamicParam(&mIsSitting_d, "IsSitting");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
    getDynamicParam(&mTerrorEmitter_d, "TerrorEmitter");
}

BOTW_EXPORT(0x02792ce0, &NPCAvoid::loadParams_);

} // namespace uking::ai
