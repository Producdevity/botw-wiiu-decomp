// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSpearAttackVertical.h"

namespace uking::action {

void SiteBossSpearAttackVertical::loadParams_() {
    botw::abi::call<void>(0x023d76dcu, this); // uking::action::SiteBossSpearAttackBase::loadParams_
    getStaticParam(&mShockWaveAttackPower_s, "ShockWaveAttackPower");
}

BOTW_EXPORT(0x023d8684, &SiteBossSpearAttackVertical::loadParams_);

} // namespace uking::action
