// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLinearFlyAttackBase.h"

namespace uking::action {

void LinearFlyAttackBase::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mAttackSpeed_s, "AttackSpeed");
    getStaticParam(&mAttackSlowDownRatio_s, "AttackSlowDownRatio");
    getStaticParam(&mTargetHeightOffset_s, "TargetHeightOffset");
    getStaticParam(&mThroughDist_s, "ThroughDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LinearFlyAttackBase::init_(sead::Heap* heap) { return true; }

bool LinearFlyAttackBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489984u, 0x10489988u, 0x10079ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10079ea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10079e98u>>(type);
}

BOTW_EXPORT(0x022e6a50, &LinearFlyAttackBase::loadParams_);

BOTW_EXPORT(0x022e620c, &LinearFlyAttackBase::init_);
BOTW_EXPORT(0x022e7074, &LinearFlyAttackBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
