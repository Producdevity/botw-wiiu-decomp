// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkMoveDistanceCheckByMapUnit.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkMoveDistanceCheckByMapUnit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c38u, 0x10488c3cu, 0x10056060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488c28u, 0x10488c2cu, 0x10056050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10056040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10056030u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10056020u>>(type);
}

BOTW_EXPORT(0x02213798, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02213338u>);
BOTW_EXPORT(0x02213930, &ForkMoveDistanceCheckByMapUnit::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x0221372c,
    &constructActionWithPad<ForkMoveDistanceCheckByMapUnit, 0x10056080u, 0x022132bcu, 0x18u>);

} // namespace uking::action
