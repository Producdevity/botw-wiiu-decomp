// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRotate.h"

namespace uking::action {

void Rotate::loadParams_() {
    getStaticParam(&mIsReturn_s, "IsReturn");
    getMapUnitParam(&mRotAxis_m, "RotAxis");
    getMapUnitParam(&mTiltAngle_m, "TiltAngle");
    getMapUnitParam(&mTiltAngularSpeed_m, "TiltAngularSpeed");
}

bool Rotate::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a388u, 0x1048a38cu, 0x10096f28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10096f18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10096f08u>>(type);
}

BOTW_EXPORT(0x02391070, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0239144c, &Rotate::loadParams_);
BOTW_EXPORT(0x023915e0, &Rotate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
