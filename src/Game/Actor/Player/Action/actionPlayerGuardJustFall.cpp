// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGuardJustFall.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerGuardJustFall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff30u, 0x10490fd0u, 0x101cfef8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cfee8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cfed8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cfec8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cfeb8u>>(type);
}

BOTW_EXPORT(0x02c949ac, &PlayerGuardJustFall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c94aec, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c945d8,
            &constructActionWithPad<PlayerGuardJustFall, 0x101cff2cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
