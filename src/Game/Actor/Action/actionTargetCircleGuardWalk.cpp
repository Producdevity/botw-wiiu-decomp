// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTargetCircleGuardWalk.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool TargetCircleGuardWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aba4u, 0x1048aba8u, 0x100afe14u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892e0u, 0x104892e4u, 0x100afe04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100afdf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100afde4u>>(type);
}

BOTW_EXPORT(0x0241e3a4, &TargetCircleGuardWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0241e234,
            &constructActionWithPad<TargetCircleGuardWalk, 0x100afe38u, 0x0241e4fcu, 0x4cu>);

} // namespace uking::action
