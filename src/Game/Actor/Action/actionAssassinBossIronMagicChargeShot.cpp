// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAssassinBossIronMagicChargeShot.h"

namespace uking::action {

void AssassinBossIronMagicChargeShot::loadParams_() {
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mIronBallPartsName_s, "IronBallPartsName");
    getStaticParam(&mLevel2AttackLifeRatio_s, "Level2AttackLifeRatio");
}

BOTW_EXPORT(0x020f1950, &AssassinBossIronMagicChargeShot::loadParams_);

} // namespace uking::action
