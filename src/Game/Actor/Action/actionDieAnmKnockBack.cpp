// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDieAnmKnockBack.h"

namespace uking::action {

bool DieAnmKnockBack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ee0u, 0x10487ee4u, 0x10031e48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487528u, 0x1048752cu, 0x10031e38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x10031e28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10031e18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10031e08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10031df8u>>(type);
}

void DieAnmKnockBack::loadParams_() {
    botw::abi::call<void>(0x022c4d7cu, this);
    getStaticParam(&mWeaponDropSpeedY_s, "WeaponDropSpeedY");
    getStaticParam(&mIsDropWeapon_s, "IsDropWeapon");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x021607e4, &DieAnmKnockBack::loadParams_);
BOTW_EXPORT(0x02160988, &DieAnmKnockBack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
