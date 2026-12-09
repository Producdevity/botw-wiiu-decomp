// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkForceGetUp.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkForceGetUp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ac4u, 0x10488ac8u, 0x10052980u>,
        sead::RuntimeTypeInfo::TypeNode<0x104887e8u, 0x104887e4u, 0x10052970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10052960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10052950u>>(type);
}

BOTW_EXPORT(0x02205d5c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021e4268u>);
BOTW_EXPORT(0x02205e98, &ForkForceGetUp::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02205cf8, &constructActionWithPad<ForkForceGetUp, 0x10052998u, 0x021e4194u, 0x4cu>);

} // namespace uking::action
