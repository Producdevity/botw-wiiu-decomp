// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimEnemyAnmBackBlownOff.h"

namespace uking::action {

bool SwimEnemyAnmBackBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa8cu, 0x1048aa90u, 0x100ac91cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aa84u, 0x1048aa88u, 0x100ac90cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ac8fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ac8ecu>>(type);
}

BOTW_EXPORT(0x0240db68, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0240e9c8u>);
BOTW_EXPORT(0x0240df54, &SwimEnemyAnmBackBlownOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
