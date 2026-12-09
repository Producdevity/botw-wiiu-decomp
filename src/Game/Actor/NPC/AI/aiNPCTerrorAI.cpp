// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/NPC/AI/aiNPCTerrorAI.h"

namespace uking::ai {

void NPCTerrorAI::loadParams_() {
    getStaticParam(&mTerrorEndTime_s, "TerrorEndTime");
    getDynamicParam(&mTerrorLayer_d, "TerrorLayer");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mIsReturnFromDemo_d, "IsReturnFromDemo");
    getDynamicParam(&mIsTimeOver_d, "IsTimeOver");
    getDynamicParam(&mIsNeedUnEquipWeapon_d, "IsNeedUnEquipWeapon");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
    getDynamicParam(&mTerrorEmitter_d, "TerrorEmitter");
}

BOTW_EXPORT(0x0332a080, &NPCTerrorAI::loadParams_);

} // namespace uking::ai
