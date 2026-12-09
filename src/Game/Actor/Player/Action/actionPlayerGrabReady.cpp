// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGrabReady.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerGrabReady::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff10u, 0x10490fb0u, 0x101cf260u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cf250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cf240u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cf230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cf220u>>(type);
}

BOTW_EXPORT(0x02c90f34, &PlayerGrabReady::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c91074, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c909ac, &constructActionWithPad<PlayerGrabReady, 0x101cf298u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
