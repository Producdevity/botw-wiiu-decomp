// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAssassinBossBgmControl.h"

namespace uking::behavior {

void AssassinBossBgmControl::enter() {
#if BOTW_GUEST_LAYOUT
    if (auto* bgm = botw::abi::call<void*>(0x03519c78u)) {
        botw::abi::call<void>(0x03510cc4u, bgm);
        botw::abi::call<void>(0x03510674u, bgm);
    }
#endif
}

BOTW_EXPORT(0x029af64c, &AssassinBossBgmControl::enter);

} // namespace uking::behavior
