// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniBeamAttack.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GuardianMiniBeamAttack::loadParams_() {
    botw::abi::call<void>(0x026a52ecu, this); // uking::ai::GuideBeamAttackEnemyBattle::loadParams_
    getStaticParam(&mHeadNodeName_s, "HeadNodeName");
    getStaticParam(&mAttackInterval_s, "AttackInterval");
    getStaticParam(&mEndShaderASFrame_s, "EndShaderASFrame");
    getStaticParam(&mLoopShaderASName_s, "LoopShaderASName");
    getStaticParam(&mEndShaderASName_s, "EndShaderASName");
    getStaticParam(&mPreLaunchEffectName_s, "PreLaunchEffectName");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsFinalBattle_s, "IsFinalBattle");
    getStaticParam(&mInDirAngle_s, "InDirAngle");
}

BOTW_EXPORT(0x02684580, &GuardianMiniBeamAttack::loadParams_);

BOTW_EXPORT(0x02682ef0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026a4a38u>);
BOTW_EXPORT(0x02684da8, &aiHandlePendingChildChange);

} // namespace uking::ai
