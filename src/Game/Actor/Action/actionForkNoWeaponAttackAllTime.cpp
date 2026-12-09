// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNoWeaponAttackAllTime.h"

namespace uking::action {

void ForkNoWeaponAttackAllTime::loadParams_() {
    botw::abi::call<void>(0x022177b4u, this); // uking::action::ForkNoWeaponAttackBase::loadParams_
    getStaticParam(&mAtDirString_s, "AtDirString");
}

BOTW_EXPORT(0x02216ff0, &ForkNoWeaponAttackAllTime::loadParams_);

} // namespace uking::action
