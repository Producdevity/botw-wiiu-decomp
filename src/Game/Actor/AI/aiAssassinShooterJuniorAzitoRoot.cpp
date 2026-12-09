#include "Game/Actor/AI/aiAssassinShooterJuniorAzitoRoot.h"

namespace uking::ai {

bool AssassinShooterJuniorAzitoRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028710ccu, this, heap);
}

void AssassinShooterJuniorAzitoRoot::leave_() { botw::abi::call<void>(0x028711acu, this); }

void AssassinShooterJuniorAzitoRoot::loadParams_() { botw::abi::call<void>(0x028711b0u, this); }

BOTW_EXPORT(0x0250356c, &AssassinShooterJuniorAzitoRoot::init_);
BOTW_EXPORT(0x02503a1c, &AssassinShooterJuniorAzitoRoot::leave_);
BOTW_EXPORT(0x02503c90, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02503ccc, &aiPostLeave);

BOTW_EXPORT(0x02503a20, &AssassinShooterJuniorAzitoRoot::loadParams_);

} // namespace uking::ai
