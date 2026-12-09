// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionElectricCableEnergized.h"

namespace uking::action {

bool ElectricCableEnergized::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488138u, 0x1048813cu, 0x10037fd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10037fc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10037fb4u>>(type);
}

BOTW_EXPORT(0x02180c70, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02180f00, &ElectricCableEnergized::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
