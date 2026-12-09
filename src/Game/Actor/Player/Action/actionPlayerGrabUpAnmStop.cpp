// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGrabUpAnmStop.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerGrabUpAnmStop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff20u, 0x10490fc0u, 0x101cf908u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cf8f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cf8e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cf8d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cf8c8u>>(type);
}

BOTW_EXPORT(0x02c93014, &PlayerGrabUpAnmStop::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c93154, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c92c90,
            &constructActionWithPad<PlayerGrabUpAnmStop, 0x101cf92cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
