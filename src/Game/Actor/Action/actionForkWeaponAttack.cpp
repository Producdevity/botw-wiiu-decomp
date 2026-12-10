// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkWeaponAttack.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkWeaponAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e84u, 0x10488e88u, 0x1005b89cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488e7cu, 0x10488e80u, 0x1005b88cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x1005b87cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005b86cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005b85cu>>(type);
}

void ForkWeaponAttack::loadParams_() {
    botw::abi::call<void>(0x02228b24u, this);
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

BOTW_EXPORT(0x02228684, &ForkWeaponAttack::loadParams_);
BOTW_EXPORT(0x02228630, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02228994u>);
BOTW_EXPORT(0x022287b8, &ForkWeaponAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022285c4, &constructActionWithPad<ForkWeaponAttack, 0x1005b8c0u, 0x02228904u, 0x28u>);

} // namespace uking::action
