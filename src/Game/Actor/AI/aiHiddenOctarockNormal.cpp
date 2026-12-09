// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHiddenOctarockNormal.h"

namespace uking::ai {

void HiddenOctarockNormal::loadParams_() {
    botw::abi::call<void>(0x025c6c6cu, this); // uking::ai::EnemyNormal::loadParams_
    getStaticParam(&mOptionHitReactionDelay_s, "OptionHitReactionDelay");
    getStaticParam(&mIsSitDown_s, "IsSitDown");
    getStaticParam(&mIsHitGround_s, "IsHitGround");
    getStaticParam(&mIsReactionByWigHit_s, "IsReactionByWigHit");
    getStaticParam(&mIsHide_s, "IsHide");
    getStaticParam(&mIsIvalidateSight_s, "IsIvalidateSight");
    getStaticParam(&mIsSealHearing_s, "IsSealHearing");
    getMapUnitParam(&mIsNearCreate_m, "IsNearCreate");
}

BOTW_EXPORT(0x026adb08, &HiddenOctarockNormal::loadParams_);

} // namespace uking::ai
