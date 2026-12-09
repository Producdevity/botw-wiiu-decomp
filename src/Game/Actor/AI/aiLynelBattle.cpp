// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void LynelBattle::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mCloseBattleRepeatMax_s, "CloseBattleRepeatMax");
    getStaticParam(&mThroughAttackRepeatNum_s, "ThroughAttackRepeatNum");
    getStaticParam(&mCloseBattleStartDist_s, "CloseBattleStartDist");
    getStaticParam(&mCloseBattleStartAngle_s, "CloseBattleStartAngle");
    getStaticParam(&mHornAttackRate_s, "HornAttackRate");
    getStaticParam(&mRoarRate_s, "RoarRate");
    getStaticParam(&mBreathStartLifeRate_s, "BreathStartLifeRate");
    getStaticParam(&mRoarStartLifeRate_s, "RoarStartLifeRate");
    getStaticParam(&mBattleEndDist_s, "BattleEndDist");
    getStaticParam(&mSkipBreathRoarRate_s, "SkipBreathRoarRate");
    getStaticParam(&mRoarFlamePartsKey_s, "RoarFlamePartsKey");
    getStaticParam(&mBreathPartsKey0_s, "BreathPartsKey0");
    getStaticParam(&mBreathPartsKey1_s, "BreathPartsKey1");
    getStaticParam(&mBreathPartsKey2_s, "BreathPartsKey2");
    getAITreeVariable(&mLynelAIFlags_a, "LynelAIFlags");
}

bool LynelBattle::init_(sead::Heap* heap) { return true; }

void LynelBattle::leave_() {}

bool LynelBattle::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b73cu, 0x1048b740u, 0x101215b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101215a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10121590u>>(type);
}

BOTW_EXPORT(0x0273e07c, &LynelBattle::loadParams_);

BOTW_EXPORT(0x0273ca60, &LynelBattle::init_);
BOTW_EXPORT(0x0273e078, &LynelBattle::leave_);
BOTW_EXPORT(0x0273efa8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0273eff0, &LynelBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
