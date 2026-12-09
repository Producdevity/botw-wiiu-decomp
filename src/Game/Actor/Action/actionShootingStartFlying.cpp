// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShootingStartFlying.h"

namespace uking::action {

bool ShootingStartFlying::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a5f0u, 0x1048a5ecu, 0x1009de30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009de20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009de10u>>(type);
}

bool ShootingStartFlying::init_(sead::Heap* heap) { return true; }

void ShootingStartFlying::leave_() {}

void ShootingStartFlying::loadParams_() {
    getStaticParam(&mInitialVelocityMax_s, "InitialVelocityMax");
    getStaticParam(&mInitialVelocityMin_s, "InitialVelocityMin");
    getStaticParam(&mInitialAngleRange_s, "InitialAngleRange");
    getStaticParam(&mLookSuccessRate_s, "LookSuccessRate");
    getStaticParam(&mMaxWaterDepth_s, "MaxWaterDepth");
    getStaticParam(&mGravity_s, "Gravity");
}

BOTW_EXPORT(0x023b2de0, &ShootingStartFlying::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b1df8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023b1e4c, &ShootingStartFlying::init_);
BOTW_EXPORT(0x023b2bf4, &ShootingStartFlying::leave_);
BOTW_EXPORT(0x023b2bf8, &ShootingStartFlying::loadParams_);

} // namespace uking::action
