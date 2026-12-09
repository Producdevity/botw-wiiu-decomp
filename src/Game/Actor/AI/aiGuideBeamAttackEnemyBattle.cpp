// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuideBeamAttackEnemyBattle.h"

namespace uking::ai {

void GuideBeamAttackEnemyBattle::loadParams_() {
    botw::abi::call<void>(0x0252e858u, this); // uking::ai::BreathAttackEnemyBattle::loadParams_
    getStaticParam(&mFluctuationRange_s, "FluctuationRange");
    getStaticParam(&mFluctuationSpan_s, "FluctuationSpan");
    getStaticParam(&mTargetOffsetY_s, "TargetOffsetY");
    getStaticParam(&mNodeName_s, "NodeName");
    getStaticParam(&mIsValidGuide_s, "IsValidGuide");
    getStaticParam(&mIsIgnoreSmallHit_s, "IsIgnoreSmallHit");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mAimEffectName_s, "AimEffectName");
}

BOTW_EXPORT(0x026a52ec, &GuideBeamAttackEnemyBattle::loadParams_);

} // namespace uking::ai
