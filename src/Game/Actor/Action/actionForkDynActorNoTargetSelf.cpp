// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkDynActorNoTargetSelf.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkDynActorNoTargetSelf::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a54u, 0x10488a58u, 0x10050f6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488a4cu, 0x10488a50u, 0x10050f5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10050f4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10050f3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10050f2cu>>(type);
}

BOTW_EXPORT(0x021fe034, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02202aa8u>);
BOTW_EXPORT(0x021fe7d0, &ForkDynActorNoTargetSelf::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021fdfc8,
            &constructActionWithPad<ForkDynActorNoTargetSelf, 0x10050facu, 0x02202a44u, 0x8u>);

} // namespace uking::action
