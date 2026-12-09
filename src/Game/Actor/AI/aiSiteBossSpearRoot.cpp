// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossSpearRoot.h"

namespace uking::ai {

void SiteBossSpearRoot::loadParams_() {
    botw::abi::call<void>(0x028c65a8u, this); // uking::ai::SiteBossRoot::loadParams_
    getStaticParam(&mThrowSpearAttackPower_s, "ThrowSpearAttackPower");
    getStaticParam(&mThrowSpearMinDmage_s, "ThrowSpearMinDmage");
    getStaticParam(&mIceSplinterAttackPower_s, "IceSplinterAttackPower");
    getStaticParam(&mIceSplinterMinDamage_s, "IceSplinterMinDamage");
}

BOTW_EXPORT(0x028d766c, &SiteBossSpearRoot::loadParams_);

} // namespace uking::ai
