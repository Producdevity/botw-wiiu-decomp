// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonSmallDamage.h"

namespace uking::action {

void GanonSmallDamage::loadParams_() {
    botw::abi::call<void>(0x022c4d7cu, this); // uking::action::KnockBackHitImpactForce::loadParams_
    getStaticParam(&mUpAS_s, "UpAS");
    getStaticParam(&mAS_s, "AS");
}

BOTW_EXPORT(0x022462b0, &GanonSmallDamage::loadParams_);

} // namespace uking::action
