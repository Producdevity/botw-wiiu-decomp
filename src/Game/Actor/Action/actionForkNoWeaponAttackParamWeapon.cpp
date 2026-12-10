// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNoWeaponAttackParamWeapon.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkNoWeaponAttackParamWeapon::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mAtkBodyName_s, "AtkBodyName");
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
}

bool ForkNoWeaponAttackParamWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488cb0u, 0x10488cb4u, 0x10057520u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10057510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10057500u>>(type);
}

void ForkNoWeaponAttackParamWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x022186a4, &ForkNoWeaponAttackParamWeapon::enter_);
BOTW_EXPORT(0x02218648, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02218950, &ForkNoWeaponAttackParamWeapon::loadParams_);
BOTW_EXPORT(0x02218cec, &ForkNoWeaponAttackParamWeapon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
