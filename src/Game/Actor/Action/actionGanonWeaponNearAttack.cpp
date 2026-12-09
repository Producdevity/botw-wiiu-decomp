// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonWeaponNearAttack.h"

namespace uking::action {

bool GanonWeaponNearAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f3cu, 0x10488f40u, 0x10061040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10060fc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10060fb8u>>(type);
}

bool GanonWeaponNearAttack::init_(sead::Heap* heap) { return true; }

void GanonWeaponNearAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAtkMinPower_s, "AtkMinPower");
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
    getStaticParam(&mAttackCancelDist_s, "AttackCancelDist");
    getStaticParam(&mAttackCancelAng_s, "AttackCancelAng");
    getStaticParam(&mBattleNodeOffsetLR_s, "BattleNodeOffsetLR");
    getStaticParam(&mBattleNodeOffsetUD_s, "BattleNodeOffsetUD");
    getStaticParam(&mIsGuardPierce_s, "IsGuardPierce");
    getStaticParam(&mIsGuardBreak_s, "IsGuardBreak");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0224db18, &GanonWeaponNearAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0224c6c0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0224c714, &GanonWeaponNearAttack::init_);
BOTW_EXPORT(0x0224d174, &GanonWeaponNearAttack::loadParams_);

} // namespace uking::action
