// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingCharacterBlownOffDie.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FlyingCharacterBlownOffDie::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104886a4u, 0x104886a8u, 0x10047abcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048869cu, 0x104886a0u, 0x10047aacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488680u, 0x1048867cu, 0x10047a9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10047a8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10047a7cu>>(type);
}

BOTW_EXPORT(0x021d7458, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d6ba8u>);
BOTW_EXPORT(0x021d760c, &FlyingCharacterBlownOffDie::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021d73f4,
            &constructActionWithPad<FlyingCharacterBlownOffDie, 0x10047ae4u, 0x021d6accu, 0x64u>);

} // namespace uking::action
