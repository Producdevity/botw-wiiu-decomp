// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDynamicAttackPowerExplode.h"

namespace uking::action {

void DynamicAttackPowerExplode::loadParams_() {
    botw::abi::call<void>(0x0217e004u, this); // base::loadParams_
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mMinDamage_s, "MinDamage");
    getStaticParam(&mPlayerDamage_s, "PlayerDamage");
}

BOTW_EXPORT(0x0217b714, &DynamicAttackPowerExplode::loadParams_);

} // namespace uking::action
