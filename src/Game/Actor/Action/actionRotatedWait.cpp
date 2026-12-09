// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRotatedWait.h"

namespace uking::action {

void RotatedWait::loadParams_() {
    getMapUnitParam(&mRotAxis_m, "RotAxis");
    getMapUnitParam(&mTiltAngle_m, "TiltAngle");
}

bool RotatedWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a390u, 0x1048a394u, 0x1009709cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009708cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009707cu>>(type);
}

BOTW_EXPORT(0x02391778, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02391960, &RotatedWait::loadParams_);
BOTW_EXPORT(0x02391ab4, &RotatedWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
