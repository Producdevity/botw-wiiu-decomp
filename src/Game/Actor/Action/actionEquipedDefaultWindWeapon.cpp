// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedDefaultWindWeapon.h"

namespace uking::action {

void EquipedDefaultWindWeapon::loadParams_() {
    botw::abi::call<void>(0x03267a68u, this); // base::loadParams_
    getStaticParam(&mWindRadius_s, "WindRadius");
    getStaticParam(&mWindRadiusLarge_s, "WindRadiusLarge");
    getStaticParam(&mWindSpeed_s, "WindSpeed");
    getStaticParam(&mWindSpeedLarge_s, "WindSpeedLarge");
    getStaticParam(&mWindSpeedRate1_s, "WindSpeedRate1");
    getStaticParam(&mWindSpeedRate2_s, "WindSpeedRate2");
    getStaticParam(&mWindSpeedRate3_s, "WindSpeedRate3");
    getStaticParam(&mWindLength_s, "WindLength");
    getStaticParam(&mCapsuleMaxSpeed_s, "CapsuleMaxSpeed");
    getStaticParam(&mWindReduceRate_s, "WindReduceRate");
    getStaticParam(&mWindReduceRateLarge_s, "WindReduceRateLarge");
    getStaticParam(&mWindFlyingDist_s, "WindFlyingDist");
    getStaticParam(&mWindFlyingDistLarge_s, "WindFlyingDistLarge");
    getStaticParam(&mWindFlyingDistRate1_s, "WindFlyingDistRate1");
    getStaticParam(&mWindFlyingDistRate2_s, "WindFlyingDistRate2");
    getStaticParam(&mWindFlyingDistRate3_s, "WindFlyingDistRate3");
}

bool EquipedDefaultWindWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488230u, 0x1048822cu, 0x1003ab9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486efcu, 0x10486f00u, 0x1003ab8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003ab6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003ab5cu>>(type);
}

BOTW_EXPORT(0x0218f268, &EquipedDefaultWindWeapon::loadParams_);

BOTW_EXPORT(0x02190530, &EquipedDefaultWindWeapon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
