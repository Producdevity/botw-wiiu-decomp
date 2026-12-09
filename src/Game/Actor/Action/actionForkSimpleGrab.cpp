// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSimpleGrab.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkSimpleGrab::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488dc4u, 0x10488dc8u, 0x1005962cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488b68u, 0x10488b6cu, 0x1005961cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005960cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100595fcu>>(type);
}

BOTW_EXPORT(0x0221f9cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0220d0bcu>);
BOTW_EXPORT(0x0221fce0, &ForkSimpleGrab::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0221f960, &constructActionWithPad<ForkSimpleGrab, 0x10059660u, 0x0220d048u, 0xcu>);

} // namespace uking::action
