// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNoWeaponAttackAllTimeMinSet.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkNoWeaponAttackAllTimeMinSet::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ca0u, 0x10488ca4u, 0x10057020u>,
        sead::RuntimeTypeInfo::TypeNode<0x104889d0u, 0x104889d4u, 0x10057010u>,
        sead::RuntimeTypeInfo::TypeNode<0x104889c8u, 0x104889ccu, 0x10057000u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x10056ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10056fe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10056fd0u>>(type);
}

BOTW_EXPORT(0x022172d8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02216f28u>);
BOTW_EXPORT(0x02217470, &ForkNoWeaponAttackAllTimeMinSet::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x0221726c,
    &constructActionWithPad<ForkNoWeaponAttackAllTimeMinSet, 0x10057044u, 0x02216e94u, 0x50u>);

} // namespace uking::action
