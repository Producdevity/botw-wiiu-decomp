// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChemicalPhysHitBreakBall.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ChemicalPhysHitBreakBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c68u, 0x10487c6cu, 0x1002b9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c60u, 0x10487c64u, 0x1002b9c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c40u, 0x10487c44u, 0x1002b9b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x1002b9a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002b998u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002b988u>>(type);
}

BOTW_EXPORT(0x021409b8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0214042cu>);
BOTW_EXPORT(0x02140bfc, &ChemicalPhysHitBreakBall::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02140954,
            &constructActionWithPad<ChemicalPhysHitBreakBall, 0x1002b9f8u, 0x02140350u, 0x6cu>);

} // namespace uking::action
