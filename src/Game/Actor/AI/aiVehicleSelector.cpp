#include "Game/Actor/AI/aiVehicleSelector.h"

namespace uking::ai {

bool VehicleSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e140u, 0x1048e144u, 0x1016dc2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016dc1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016dc0cu>>(type);
}

BOTW_EXPORT(0x0295c138, (&constructAiZero<VehicleSelector, kAiCtor, 0x1016dc80u>));
BOTW_EXPORT(0x0295c19c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0295c3f4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0295c430, &aiPostLeave);
BOTW_EXPORT(0x0295c43c, &VehicleSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
