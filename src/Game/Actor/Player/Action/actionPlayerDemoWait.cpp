// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDemoWait.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerDemoWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fec4u, 0x10490f68u, 0x101cc9f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cc9e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cc9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cc9c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cc9b8u>>(type);
}

BOTW_EXPORT(0x02c7e6c4, &PlayerDemoWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c7e804, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c7ddd4, &constructActionWithPad<PlayerDemoWait, 0x101cca7cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
