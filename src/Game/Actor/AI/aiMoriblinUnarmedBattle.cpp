#include "Game/Actor/AI/aiMoriblinUnarmedBattle.h"

namespace uking::ai {

bool MoriblinUnarmedBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool MoriblinUnarmedBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ccd8u, 0x1048ccd4u, 0x101297c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10129788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10129778u>>(type);
}

void MoriblinUnarmedBattle::loadParams_() {
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
    getStaticParam(&mAttackStartRotate_s, "AttackStartRotate");
    getStaticParam(&mPursuingAttackInterval_s, "PursuingAttackInterval");
    getStaticParam(&mPursuingAttackStartAng_s, "PursuingAttackStartAng");
}

BOTW_EXPORT(0x0276ec50, &MoriblinUnarmedBattle::loadParams_);
BOTW_EXPORT(0x0276da30, &MoriblinUnarmedBattle::isChangeable);
BOTW_EXPORT(0x0276f5ac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0276f5e8, &aiPostLeave);
BOTW_EXPORT(0x0276f5f4, &MoriblinUnarmedBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
