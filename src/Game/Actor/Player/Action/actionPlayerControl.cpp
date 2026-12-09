// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerControl.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerControl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe80u, 0x10490ef4u, 0x101c9ac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c9ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c9aa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c9a90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c9a80u>>(type);
}

BOTW_EXPORT(0x02c6a17c, &PlayerControl::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c6a2bc, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c69db8, &constructActionWithPad<PlayerControl, 0x101c9af4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
