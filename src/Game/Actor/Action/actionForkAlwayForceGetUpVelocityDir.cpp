// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwayForceGetUpVelocityDir.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkAlwayForceGetUpVelocityDir::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887f0u, 0x104887ecu, 0x1004b148u>,
        sead::RuntimeTypeInfo::TypeNode<0x104887e8u, 0x104887e4u, 0x1004b138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004b128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004b118u>>(type);
}

BOTW_EXPORT(0x021e3b14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021e4268u>);
BOTW_EXPORT(0x021e3df0, &ForkAlwayForceGetUpVelocityDir::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x021e3ab0,
    &constructActionWithPad<ForkAlwayForceGetUpVelocityDir, 0x1004b170u, 0x021e4194u, 0x4cu>);

} // namespace uking::action
