// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWolfLinkRushAttack.h"

namespace uking::ai {

bool WolfLinkRushAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e38cu, 0x1048e388u, 0x10176a38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10176a28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10176a18u>>(type);
}

void WolfLinkRushAttack::leave_() {}

void WolfLinkRushAttack::loadParams_() {
    getStaticParam(&mAttackPosOffsetLength_s, "AttackPosOffsetLength");
    getStaticParam(&mAllowUpdateTimerLength_s, "AllowUpdateTimerLength");
    getStaticParam(&mCheckSafeGround_s, "CheckSafeGround");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0299e394, &WolfLinkRushAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0299d35c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0299da7c, &WolfLinkRushAttack::leave_);
BOTW_EXPORT(0x0299da80, &WolfLinkRushAttack::loadParams_);

} // namespace uking::ai
