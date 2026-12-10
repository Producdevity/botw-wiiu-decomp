// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorOctarockHideHPGage.h"

namespace uking::behavior {

void OctarockHideHPGage::calc() {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(0x029c9d80u, this) != 0)
        botw::abi::call<void>(0x029c9e2cu, this);
    else
        botw::abi::call<void>(0x029c9eb4u, this);
#endif
}

BOTW_EXPORT(0x029c9f3c, &OctarockHideHPGage::calc);

} // namespace uking::behavior
