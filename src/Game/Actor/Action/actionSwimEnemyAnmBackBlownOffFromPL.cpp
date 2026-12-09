// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimEnemyAnmBackBlownOffFromPL.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SwimEnemyAnmBackBlownOffFromPL::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa98u, 0x1048aa94u, 0x100aca94u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aa8cu, 0x1048aa90u, 0x100aca84u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aa84u, 0x1048aa88u, 0x100aca74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aca64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aca54u>>(type);
}

BOTW_EXPORT(0x0240e0b4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0240db68u>);
BOTW_EXPORT(0x0240e364, &SwimEnemyAnmBackBlownOffFromPL::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x0240e050,
    &constructActionWithPad<SwimEnemyAnmBackBlownOffFromPL, 0x100acab8u, 0x0240dadcu, 0x5cu>);

} // namespace uking::action
