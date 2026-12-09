// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyNoiseTarget.h"

namespace uking::ai {

bool EnemyNoiseTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd70u, 0x1048bd6cu, 0x100ed1ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ed1bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ed1acu>>(type);
}

bool EnemyNoiseTarget::init_(sead::Heap* heap) { return true; }

void EnemyNoiseTarget::loadParams_() {
    getStaticParam(&mLostTime_s, "LostTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mRerouteTimeMin_s, "RerouteTimeMin");
    getStaticParam(&mRerouteTimeMax_s, "RerouteTimeMax");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mShieldIdx_s, "ShieldIdx");
    getStaticParam(&mSearchShieldDist_s, "SearchShieldDist");
    getStaticParam(&mNoShieldSearchDist_s, "NoShieldSearchDist");
    getStaticParam(&mUnReachableToRepathDist_s, "UnReachableToRepathDist");
    getStaticParam(&mNoShieldEquipWpIdx_s, "NoShieldEquipWpIdx");
    getStaticParam(&mTooFarPathDist_s, "TooFarPathDist");
    getAITreeVariable(&mIsTrgChangeUnderWaterState_a, "IsTrgChangeUnderWaterState");
}

void EnemyNoiseTarget::leave_() { botw::abi::call<void>(0x025bee94u, this); }

BOTW_EXPORT(0x025c18e4, &EnemyNoiseTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025bee8c, &EnemyNoiseTarget::init_);
BOTW_EXPORT(0x025c1038, &EnemyNoiseTarget::loadParams_);

BOTW_EXPORT(0x025c1034, &EnemyNoiseTarget::leave_);

} // namespace uking::ai
