// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianChargeBeam.h"

namespace uking::action {

void GuardianChargeBeam::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
    getStaticParam(&mChargeRadius_s, "ChargeRadius");
    getStaticParam(&mColor_s, "Color");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool GuardianChargeBeam::init_(sead::Heap* heap) { return true; }

void GuardianChargeBeam::leave_() {}

bool GuardianChargeBeam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048929cu, 0x104892a0u, 0x10068308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100682f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100682e8u>>(type);
}

BOTW_EXPORT(0x0226e574, &GuardianChargeBeam::loadParams_);

BOTW_EXPORT(0x0226e3c8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0226e41c, &GuardianChargeBeam::init_);
BOTW_EXPORT(0x0226e570, &GuardianChargeBeam::leave_);
BOTW_EXPORT(0x0226ea0c, &GuardianChargeBeam::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
