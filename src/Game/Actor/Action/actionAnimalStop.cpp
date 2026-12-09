// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalStop.h"

namespace uking::action {

void AnimalStop::loadParams_() {
    botw::abi::call<void>(0x032d44e0u, this); // uking::action::HorseWaitAction::loadParams_
    getStaticParam(&mIsFixAxisY_s, "IsFixAxisY");
}

BOTW_EXPORT(0x020c8f7c, &AnimalStop::loadParams_);

} // namespace uking::action
