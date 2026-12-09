// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLandHumEnemyThrowWeapon.h"

namespace uking::ai {

bool LandHumEnemyThrowWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c85cu, 0x1048c860u, 0x1011ab18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011ab08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011aaf8u>>(type);
}

void LandHumEnemyThrowWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x027079b8u, this, params);
}

void LandHumEnemyThrowWeapon::leave_() {}

void LandHumEnemyThrowWeapon::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mThrowWeaponNearDist_s, "ThrowWeaponNearDist");
    getStaticParam(&mWaitTimeMax_s, "WaitTimeMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LandHumEnemyThrowWeapon::isChangeable() const { return false; }

BOTW_EXPORT(0x02709220, &LandHumEnemyThrowWeapon::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02707764, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02707a68, &LandHumEnemyThrowWeapon::enter_);
BOTW_EXPORT(0x02708900, &LandHumEnemyThrowWeapon::leave_);
BOTW_EXPORT(0x02708904, &LandHumEnemyThrowWeapon::loadParams_);

BOTW_EXPORT(0x027092dc, &LandHumEnemyThrowWeapon::isChangeable);

} // namespace uking::ai
