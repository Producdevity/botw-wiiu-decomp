// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossSpearThrow.h"

namespace uking::ai {

void SiteBossSpearThrow::loadParams_() {
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAtMnDamage_s, "AtMnDamage");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mThrowActorName_s, "ThrowActorName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SiteBossSpearThrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db78u, 0x1048db7cu, 0x10159e08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10159df8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10159de8u>>(type);
}

bool SiteBossSpearThrow::isChangeable() const { return true; }

BOTW_EXPORT(0x028d9738, &SiteBossSpearThrow::loadParams_);

BOTW_EXPORT(0x028da054, &SiteBossSpearThrow::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028da110, &SiteBossSpearThrow::isChangeable);

} // namespace uking::ai
