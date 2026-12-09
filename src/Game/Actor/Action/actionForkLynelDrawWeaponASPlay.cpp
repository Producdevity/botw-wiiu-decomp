// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkLynelDrawWeaponASPlay.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkLynelDrawWeaponASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c10u, 0x10488c14u, 0x10055a98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488c08u, 0x10488c0cu, 0x10055a88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10055a78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10055a68u>>(type);
}

BOTW_EXPORT(0x02212800, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022120f0u>);
BOTW_EXPORT(0x02212998, &ForkLynelDrawWeaponASPlay::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0221279c,
            &constructActionWithPad<ForkLynelDrawWeaponASPlay, 0x10055ab0u, 0x0221202cu, 0x1cu>);

} // namespace uking::action
