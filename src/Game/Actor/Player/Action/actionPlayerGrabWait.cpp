// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGrabWait.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerGrabWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff24u, 0x10490fc4u, 0x101cfa74u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cfa64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cfa54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cfa44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cfa34u>>(type);
}

BOTW_EXPORT(0x02c93558, &PlayerGrabWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c93698, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c931b4, &constructActionWithPad<PlayerGrabWait, 0x101cfa98u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
