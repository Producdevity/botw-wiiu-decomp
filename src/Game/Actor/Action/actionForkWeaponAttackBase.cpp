// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkWeaponAttackBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkWeaponAttackBase::loadParams_() {
    botw::abi::call<void>(0x021f5edcu, this); // base::loadParams_
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mIsNoRod_s, "IsNoRod");
}

bool ForkWeaponAttackBase::init_(sead::Heap* heap) { return true; }

bool ForkWeaponAttackBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e7cu, 0x10488e80u, 0x1005ba18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x1005ba08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005b9f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005b9e8u>>(type);
}

void ForkWeaponAttackBase::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x021f5eccu, this);
    detail::writeField<u8>(this, 0x34, static_cast<u8>(0u));
    mFlags.set(Flag_Changeable);
}

void ForkWeaponAttackBase::leave_() { detail::vcallAt<void>(this, 0xc, 0x10c); }

BOTW_EXPORT(0x022289f0, &ForkWeaponAttackBase::enter_);
BOTW_EXPORT(0x02228b14, &ForkWeaponAttackBase::leave_);
BOTW_EXPORT(0x02228b24, &ForkWeaponAttackBase::loadParams_);

BOTW_EXPORT(0x02228994, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021f5e78u>);
BOTW_EXPORT(0x022289e8, &ForkWeaponAttackBase::init_);
BOTW_EXPORT(0x02228ea4, &ForkWeaponAttackBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
