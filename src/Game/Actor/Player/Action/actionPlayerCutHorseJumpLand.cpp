// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutHorseJumpLand.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerCutHorseJumpLand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe98u, 0x10490f0cu, 0x101ca7fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ca7ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ca7dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ca7ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ca7bcu>>(type);
}

BOTW_EXPORT(0x02c6fc4c, &PlayerCutHorseJumpLand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c6fd8c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c6f6f0,
            &constructActionWithPad<PlayerCutHorseJumpLand, 0x101ca848u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
