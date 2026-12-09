// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkModelFadeOut.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkModelFadeOut::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c18u, 0x10488c1cu, 0x10055be0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10055bd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10055bc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10055bb0u>>(type);
}

BOTW_EXPORT(0x02212af8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x02212ce0, &ForkModelFadeOut::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02212a94, &constructActionWithPad<ForkModelFadeOut, 0x10055bf8u, 0x0221d928u, 0x8u>);

} // namespace uking::action
