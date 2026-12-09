// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAssassinBossIronMagicChargeShot.h"

namespace uking::action {

void AssassinBossIronMagicChargeShot::loadParams_() {
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mIronBallPartsName_s, "IronBallPartsName");
    getStaticParam(&mLevel2AttackLifeRatio_s, "Level2AttackLifeRatio");
}

void AssassinBossIronMagicChargeShot::leave_() {}

bool AssassinBossIronMagicChargeShot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487734u, 0x10487738u, 0x1001e390u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001e2d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001e2c8u>>(type);
}

BOTW_EXPORT(0x020f1950, &AssassinBossIronMagicChargeShot::loadParams_);

BOTW_EXPORT(0x020f194c, &AssassinBossIronMagicChargeShot::leave_);
BOTW_EXPORT(0x020f1f08, &AssassinBossIronMagicChargeShot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
