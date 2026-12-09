// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHiddenOctarockNormal.h"
#include "Game/Actor/AI/aiSkeleton.h"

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

bool HiddenOctarockNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025c2384u, this, heap);
}

bool HiddenOctarockNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c57cu, 0x1048c580u, 0x1010e730u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x1010e710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010e700u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010e6f0u>>(type);
}

BOTW_EXPORT(0x026adb08, &HiddenOctarockNormal::loadParams_);

BOTW_EXPORT(0x026ac9dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025c21d0u>);
BOTW_EXPORT(0x026aca30, &HiddenOctarockNormal::init_);
BOTW_EXPORT(0x026ae538, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026ae59c, &HiddenOctarockNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
