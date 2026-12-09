// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiIAIAttack.h"

namespace uking::ai {

void IAIAttack::loadParams_() {
    getStaticParam(&mOffsetLR_s, "OffsetLR");
    getStaticParam(&mCloseDistLR_s, "CloseDistLR");
    getStaticParam(&mClsoeDistFB_s, "ClsoeDistFB");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIsAbleSkipNear_s, "IsAbleSkipNear");
    getStaticParam(&mTiredAngle_s, "TiredAngle");
}

BOTW_EXPORT(0x026ca37c, &IAIAttack::loadParams_);

} // namespace uking::ai
