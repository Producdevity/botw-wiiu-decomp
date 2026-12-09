// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTackleMove.h"

namespace uking::action {

void TackleMove::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFailAngle_s, "FailAngle");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool TackleMove::init_(sead::Heap* heap) { return true; }

void TackleMove::leave_() {}

bool TackleMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c30u, 0x10489c34u, 0x100af60cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100af5fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100af5ecu>>(type);
}

BOTW_EXPORT(0x0241c474, &TackleMove::loadParams_);

BOTW_EXPORT(0x0241bce0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0241bd34, &TackleMove::init_);
BOTW_EXPORT(0x0241c470, &TackleMove::leave_);
BOTW_EXPORT(0x0241c980, &TackleMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
