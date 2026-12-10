#include "Game/Actor/Action/actionSpotBgmTriggerAction.h"

namespace uking::action {

bool SpotBgmTriggerAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe18u, 0x1049405cu, 0x102d3d80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d3d70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d3d60u>>(type);
}

void SpotBgmTriggerAction::loadParams_() {
    getDynamicParam(&mSound_d, "Sound");
    getMapUnitParam(&mIsStopWithoutReductionY_m, "IsStopWithoutReductionY");
    getMapUnitParam(&mSound_m, "Sound");
}

BOTW_EXPORT(0x0350e3d0, &SpotBgmTriggerAction::loadParams_);
BOTW_EXPORT(0x0350e808, &SpotBgmTriggerAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
