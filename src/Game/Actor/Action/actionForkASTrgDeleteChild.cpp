// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgDeleteChild.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkASTrgDeleteChild::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104888bcu, 0x104888c0u, 0x1004d5f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888b4u, 0x104888b8u, 0x1004d5e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004d5d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004d5c8u>>(type);
}

BOTW_EXPORT(0x021ecaf8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021ec7f0u>);
BOTW_EXPORT(0x021eccd4, &ForkASTrgDeleteChild::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021eca94,
            &constructActionWithPad<ForkASTrgDeleteChild, 0x1004d620u, 0x021ec78cu, 0x0u>);

} // namespace uking::action
