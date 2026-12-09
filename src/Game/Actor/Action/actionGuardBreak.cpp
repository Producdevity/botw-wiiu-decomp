// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardBreak.h"

namespace uking::action {

void GuardBreak::loadParams_() {
    getStaticParam(&mKnockBackTime_s, "KnockBackTime");
    getStaticParam(&mDropIdx_s, "DropIdx");
    getStaticParam(&mHitImpactForce_s, "HitImpactForce");
    getStaticParam(&mVelReduce_s, "VelReduce");
    getStaticParam(&mWeaponVel_s, "WeaponVel");
    getStaticParam(&mWeaponVelY_s, "WeaponVelY");
}

bool GuardBreak::init_(sead::Heap* heap) { return true; }

void GuardBreak::leave_() {}

bool GuardBreak::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489260u, 0x1048925cu, 0x10067940u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10067930u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10067920u>>(type);
}

BOTW_EXPORT(0x0226c240, &GuardBreak::loadParams_);

BOTW_EXPORT(0x0226bac8, &GuardBreak::init_);
BOTW_EXPORT(0x0226c23c, &GuardBreak::leave_);
BOTW_EXPORT(0x0226c61c, &GuardBreak::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0226c6e8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
