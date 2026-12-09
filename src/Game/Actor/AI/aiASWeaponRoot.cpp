// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiASWeaponRoot.h"

namespace uking::ai {

void ASWeaponRoot::loadParams_() {
    botw::abi::call<void>(0x0327d848u, this); // uking::ai::WeaponRootAI::loadParams_
    getStaticParam(&mEquiped_s, "Equiped");
    getStaticParam(&mUnEquiped_s, "UnEquiped");
    getStaticParam(&mThrown_s, "Thrown");
    getStaticParam(&mStick_s, "Stick");
    getStaticParam(&mCancelStick_s, "CancelStick");
}

BOTW_EXPORT(0x02504464, &ASWeaponRoot::loadParams_);

} // namespace uking::ai
