// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossReaction.h"

namespace uking::ai {

void SiteBossReaction::loadParams_() {
    botw::abi::call<void>(0x025a1c34u, this); // uking::ai::EnemyDefaultReaction::loadParams_
    getStaticParam(&mIsChangeEffectiveDamage_s, "IsChangeEffectiveDamage");
}

BOTW_EXPORT(0x028c0f50, &SiteBossReaction::loadParams_);

} // namespace uking::ai
