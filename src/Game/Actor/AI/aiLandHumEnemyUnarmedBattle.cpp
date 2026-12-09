// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLandHumEnemyUnarmedBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void LandHumEnemyUnarmedBattle::loadParams_() {
    botw::abi::call<void>(0x0277eed4u, this); // base::loadParams_
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mEquipItemSearchIdx_s, "EquipItemSearchIdx");
    getStaticParam(&mSearchWeaponDist_s, "SearchWeaponDist");
    getStaticParam(&mSearchBaseWeaponDist_s, "SearchBaseWeaponDist");
    getStaticParam(&mSearchWeaponTargetDist_s, "SearchWeaponTargetDist");
    getStaticParam(&mSearchBowTargetDist_s, "SearchBowTargetDist");
    getStaticParam(&mGrabCheckRadius_s, "GrabCheckRadius");
    getStaticParam(&mSearchObjectDist_s, "SearchObjectDist");
    getStaticParam(&mItemChaseableSpd_s, "ItemChaseableSpd");
    getStaticParam(&mAttOffset_s, "AttOffset");
    getStaticParam(&mCanGrabHeavy_s, "CanGrabHeavy");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mExplosivesAvoidDist_s, "ExplosivesAvoidDist");
    getStaticParam(&mExplosivesAvoidSpeed_s, "ExplosivesAvoidSpeed");
    getStaticParam(&mExplosivesAvoidAng_s, "ExplosivesAvoidAng");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mOnCoHitAllowGrabAngle_s, "OnCoHitAllowGrabAngle");
}

bool LandHumEnemyUnarmedBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c868u, 0x1048c864u, 0x1011adc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bc40u, 0x1048bc44u, 0x1011ada8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011ad98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011ad88u>>(type);
}

BOTW_EXPORT(0x0270ec80, &LandHumEnemyUnarmedBattle::loadParams_);

BOTW_EXPORT(0x02711ab4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02711c08, &LandHumEnemyUnarmedBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
