// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerStepAttack.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerStepAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490044u, 0x104910e0u, 0x101d95ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d95bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d957cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d956cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d955cu>>(type);
}

void PlayerStepAttack::loadParams_() { getStaticParam(&mJumpHeight_s, "JumpHeight"); }

bool PlayerStepAttack::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cdca18, &PlayerStepAttack::isChangeable);
BOTW_EXPORT(0x02cdc580, &PlayerStepAttack::loadParams_);
BOTW_EXPORT(0x02cdc884, &PlayerStepAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cdc9c4, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cdbeb4, &constructActionWithPad<PlayerStepAttack, 0x101d961cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
