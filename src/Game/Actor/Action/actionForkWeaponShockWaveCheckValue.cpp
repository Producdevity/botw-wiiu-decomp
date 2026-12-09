// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkWeaponShockWaveCheckValue.h"

namespace uking::action {

void ForkWeaponShockWaveCheckValue::loadParams_() {
    botw::abi::call<void>(0x02229c50u, this); // uking::action::ForkWeaponShockWave::loadParams_
    getStaticParam(&mAtEventValue_s, "AtEventValue");
}

BOTW_EXPORT(0x0222a28c, &ForkWeaponShockWaveCheckValue::loadParams_);

} // namespace uking::action
