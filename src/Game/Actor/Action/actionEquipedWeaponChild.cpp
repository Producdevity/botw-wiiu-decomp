// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedWeaponChild.h"

namespace uking::action {

void EquipedWeaponChild::loadParams_() {
    botw::abi::call<void>(0x032613e4u, this); // base::loadParams_
    getStaticParam(&mIsChangeScale_s, "IsChangeScale");
}

BOTW_EXPORT(0x03268d38, &EquipedWeaponChild::loadParams_);

} // namespace uking::action
