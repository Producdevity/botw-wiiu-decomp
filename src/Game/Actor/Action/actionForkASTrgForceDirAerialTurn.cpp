// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgForceDirAerialTurn.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkASTrgForceDirAerialTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488910u, 0x1048890cu, 0x1004dd40u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888a0u, 0x1048889cu, 0x1004dd30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004dd20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004dd10u>>(type);
}

BOTW_EXPORT(0x021edf10, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021eb51cu>);
BOTW_EXPORT(0x021ee444, &ForkASTrgForceDirAerialTurn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021edea4,
            &constructActionWithPad<ForkASTrgForceDirAerialTurn, 0x1004dd7cu, 0x021eb45cu, 0x28u>);

} // namespace uking::action
