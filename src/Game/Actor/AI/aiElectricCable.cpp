// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiElectricCable.h"

namespace uking::ai {

bool ElectricCable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc00u, 0x1048bc04u, 0x100e7528u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e7518u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e7508u>>(type);
}

void ElectricCable::leave_() {}

void ElectricCable::loadParams_() { getMapUnitParam(&mIsDisplayOnUI_m, "IsDisplayOnUI"); }

BOTW_EXPORT(0x0258e90c, &ElectricCable::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0258e5e8, &ElectricCable::leave_);
BOTW_EXPORT(0x0258e5ec, &ElectricCable::loadParams_);

} // namespace uking::ai
