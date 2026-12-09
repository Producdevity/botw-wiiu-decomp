// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterSurfaceModelOnly.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void WaterSurfaceModelOnly::loadParams_() {
    getMapUnitParam(&mFlowSpeedFactor_m, "FlowSpeedFactor");
}

bool WaterSurfaceModelOnly::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104871c8u, 0x104871ccu, 0x10012844u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10012834u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10012824u>>(type);
}

BOTW_EXPORT(0x02093a58, &constructAction<WaterSurfaceModelOnly, 0x10012878u>);
BOTW_EXPORT(0x02093ac4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02093bd4, &WaterSurfaceModelOnly::loadParams_);
BOTW_EXPORT(0x02093cf4, &WaterSurfaceModelOnly::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
