// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMoriblinSpearNearBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool MoriblinSpearNearBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ccccu, 0x1048ccd0u, 0x1012954cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012953cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012952cu>>(type);
}

void MoriblinSpearNearBattle::leave_() {}

void MoriblinSpearNearBattle::loadParams_() {
    getStaticParam(&mBackWalkPer_s, "BackWalkPer");
    getStaticParam(&mBackStepPer_s, "BackStepPer");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool MoriblinSpearNearBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x0276d790, &MoriblinSpearNearBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0276d84c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0276d8a0, &MoriblinSpearNearBattle::leave_);
BOTW_EXPORT(0x0276d034, &MoriblinSpearNearBattle::loadParams_);

BOTW_EXPORT(0x0276c754, &MoriblinSpearNearBattle::isChangeable);

} // namespace uking::ai
