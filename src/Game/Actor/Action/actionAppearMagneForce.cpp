// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAppearMagneForce.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool AppearMagneForce::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104875e0u, 0x104875dcu, 0x1001a8e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001a898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001a888u>>(type);
}

void AppearMagneForce::loadParams_() {
    getStaticParam(&mMaxMagneForceRange_s, "MaxMagneForceRange");
    getStaticParam(&mMinMagneForceRange_s, "MinMagneForceRange");
    getStaticParam(&mMagneControlSpeed_s, "MagneControlSpeed");
    getStaticParam(&mMagneForceRadius_s, "MagneForceRadius");
    getStaticParam(&mMagneForceDamp_s, "MagneForceDamp");
    getStaticParam(&mMagneForceVelRate_s, "MagneForceVelRate");
    getStaticParam(&mObjectTerror_s, "ObjectTerror");
    getStaticParam(&mMagneShootSpeed_s, "MagneShootSpeed");
    getStaticParam(&mMagneControlRotateSpeed_s, "MagneControlRotateSpeed");
    getStaticParam(&mMagneControlUpDownSpeed_s, "MagneControlUpDownSpeed");
    getStaticParam(&mResistanceSpeedScale_s, "ResistanceSpeedScale");
    getStaticParam(&mMaxMagneHeight_s, "MaxMagneHeight");
    getStaticParam(&mCancelAngle_s, "CancelAngle");
    getStaticParam(&mCancelHeight_s, "CancelHeight");
    getStaticParam(&mCancelAngleFixed_s, "CancelAngleFixed");
    getStaticParam(&mCancelHeightFixed_s, "CancelHeightFixed");
    getStaticParam(&mGyroUpDownSpeed_s, "GyroUpDownSpeed");
    getStaticParam(&mGyroRotateSpeed_s, "GyroRotateSpeed");
}

bool AppearMagneForce::init_(sead::Heap* heap) {
    (void)heap;
    detail::writePtr(this, 0xbc, detail::fieldPtr(this, 0x68));
    return true;
}

BOTW_EXPORT(0x020d6214, &AppearMagneForce::init_);
BOTW_EXPORT(0x020d99b0, &AppearMagneForce::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020d89ec, &AppearMagneForce::loadParams_);

} // namespace uking::action
