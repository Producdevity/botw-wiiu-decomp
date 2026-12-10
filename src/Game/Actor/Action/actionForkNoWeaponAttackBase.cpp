// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNoWeaponAttackBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkNoWeaponAttackBase::init_(sead::Heap* heap) { return true; }

void ForkNoWeaponAttackBase::leave_() {}

bool ForkNoWeaponAttackBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104889c8u, 0x104889ccu, 0x10057198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x10057188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10057178u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10057168u>>(type);
}

void ForkNoWeaponAttackBase::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x021f5eccu, this);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02217774, &ForkNoWeaponAttackBase::enter_);
BOTW_EXPORT(0x0221776c, &ForkNoWeaponAttackBase::init_);
BOTW_EXPORT(0x022177b0, &ForkNoWeaponAttackBase::leave_);
BOTW_EXPORT(0x02217fd8, &ForkNoWeaponAttackBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
