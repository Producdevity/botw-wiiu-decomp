// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutAfterJump.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerCutAfterJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe84u, 0x10490ef8u, 0x101c9c7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c9c6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c9c2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c9c1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c9c0cu>>(type);
}

bool PlayerCutAfterJump::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c6ae38, &PlayerCutAfterJump::isChangeable);
BOTW_EXPORT(0x02c6aca4, &PlayerCutAfterJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c6ade4, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c6a31c,
            &constructActionWithPad<PlayerCutAfterJump, 0x101c9cc0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
