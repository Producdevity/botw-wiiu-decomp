// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniChangeWeapon.h"

namespace uking::ai {

bool GuardianMiniChangeWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c4a0u, 0x1048c49cu, 0x101097a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10109770u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10109760u>>(type);
}

void GuardianMiniChangeWeapon::loadParams_() {
    getStaticParam(&mRotValue_s, "RotValue");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRootNodeName_s, "RootNodeName");
    getStaticParam(&mDamageNodeName_s, "DamageNodeName");
    getStaticParam(&mDamageASName_s, "DamageASName");
}

bool GuardianMiniChangeWeapon::isChangeable() const { return false; }

BOTW_EXPORT(0x02689e78, &GuardianMiniChangeWeapon::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02689b18, &GuardianMiniChangeWeapon::loadParams_);

BOTW_EXPORT(0x02689f34, &GuardianMiniChangeWeapon::isChangeable);

} // namespace uking::ai
