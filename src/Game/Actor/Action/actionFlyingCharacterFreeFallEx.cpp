// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingCharacterFreeFallEx.h"

namespace uking::action {

void FlyingCharacterFreeFallEx::loadParams_() {
    botw::abi::call<void>(0x021d7ec8u, this); // base::loadParams_
    getStaticParam(&mGravityScaleRate_s, "GravityScaleRate");
}

BOTW_EXPORT(0x021d91e0, &FlyingCharacterFreeFallEx::loadParams_);

} // namespace uking::action
