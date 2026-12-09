// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkDropWeaponWithSpeed.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkDropWeaponWithSpeed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a3cu, 0x10488a40u, 0x10050adcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488a34u, 0x10488a38u, 0x10050accu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10050abcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10050aacu>>(type);
}

BOTW_EXPORT(0x021fcdc4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021fd2dcu>);
BOTW_EXPORT(0x021fd14c, &ForkDropWeaponWithSpeed::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021fcd60,
            &constructActionWithPad<ForkDropWeaponWithSpeed, 0x10050b00u, 0x021fd248u, 0x14u>);

} // namespace uking::action
