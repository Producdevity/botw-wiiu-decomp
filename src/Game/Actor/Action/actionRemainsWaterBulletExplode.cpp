// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWaterBulletExplode.h"

namespace uking::action {

void RemainsWaterBulletExplode::loadParams_() {
    botw::abi::call<void>(0x021ccea8u, this); // uking::action::Explode::loadParams_
    getStaticParam(&mMaxDamage_s, "MaxDamage");
    getStaticParam(&mMinDamage_s, "MinDamage");
}

BOTW_EXPORT(0x0237aa5c, &RemainsWaterBulletExplode::loadParams_);

} // namespace uking::action
