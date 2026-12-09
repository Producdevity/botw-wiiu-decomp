// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGrabStand.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerGrabStand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff14u, 0x10490fb4u, 0x101cf3e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cf3d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cf3c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cf3b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cf3a0u>>(type);
}

BOTW_EXPORT(0x02c914b0, &PlayerGrabStand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c915f0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c910d4, &constructActionWithPad<PlayerGrabStand, 0x101cf414u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
