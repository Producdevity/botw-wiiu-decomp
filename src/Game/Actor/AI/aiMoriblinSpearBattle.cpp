// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMoriblinSpearBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void MoriblinSpearBattle::loadParams_() {
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
    getStaticParam(&mAttackStartRotate_s, "AttackStartRotate");
    getStaticParam(&mForceAttackDist_s, "ForceAttackDist");
}

bool MoriblinSpearBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool MoriblinSpearBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ccc8u, 0x1048ccc4u, 0x10129288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10129250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10129240u>>(type);
}

BOTW_EXPORT(0x0276bbd8, &MoriblinSpearBattle::loadParams_);

BOTW_EXPORT(0x0276a778, &MoriblinSpearBattle::isChangeable);
BOTW_EXPORT(0x0276c57c, &MoriblinSpearBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
