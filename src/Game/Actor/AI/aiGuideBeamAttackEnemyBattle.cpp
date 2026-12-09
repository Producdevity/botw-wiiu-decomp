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

bool GuideBeamAttackEnemyBattle::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0252e008u, this, heap);
}

bool GuideBeamAttackEnemyBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c470u, 0x1048c46cu, 0x1010d138u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b6fcu, 0x1048b700u, 0x1010d100u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010d0f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010d0e0u>>(type);
}

BOTW_EXPORT(0x026a52ec, &GuideBeamAttackEnemyBattle::loadParams_);

BOTW_EXPORT(0x026a4aec, &GuideBeamAttackEnemyBattle::init_);
BOTW_EXPORT(0x026a5a0c, &GuideBeamAttackEnemyBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
