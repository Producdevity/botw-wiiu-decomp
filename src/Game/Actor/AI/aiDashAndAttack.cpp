// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDashAndAttack.h"

namespace uking::ai {

bool DashAndAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b934u, 0x1048b930u, 0x100dee00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dedf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dede0u>>(type);
}

bool DashAndAttack::init_(sead::Heap* heap) { return true; }

void DashAndAttack::leave_() {}

void DashAndAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackFrame_s, "AttackFrame");
    getStaticParam(&mOffsetLR_s, "OffsetLR");
    getStaticParam(&mAttackRange_s, "AttackRange");
    getStaticParam(&mTiredAngle_s, "TiredAngle");
    getStaticParam(&mTargetSpeedClampMax_s, "TargetSpeedClampMax");
    getStaticParam(&mIsAbleSkipNear_s, "IsAbleSkipNear");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
}

BOTW_EXPORT(0x0255cd14, &DashAndAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0255b938, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0255b98c, &DashAndAttack::init_);
BOTW_EXPORT(0x0255c434, &DashAndAttack::leave_);
BOTW_EXPORT(0x0255c438, &DashAndAttack::loadParams_);

} // namespace uking::ai
