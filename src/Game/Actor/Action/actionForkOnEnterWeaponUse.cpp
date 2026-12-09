// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkOnEnterWeaponUse.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkOnEnterWeaponUse::loadParams_() { getStaticParam(&mWeaponIdx_s, "WeaponIdx"); }

bool ForkOnEnterWeaponUse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488cf8u, 0x10488cfcu, 0x10057a6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10057a5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10057a4cu>>(type);
}

BOTW_EXPORT(0x02219798, &constructAction<ForkOnEnterWeaponUse, 0x10057a98u>);
BOTW_EXPORT(0x02219804, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0221991c, &ForkOnEnterWeaponUse::loadParams_);
BOTW_EXPORT(0x02219a50, &ForkOnEnterWeaponUse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
