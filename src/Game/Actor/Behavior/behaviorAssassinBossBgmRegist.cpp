// Verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAssassinBossBgmRegist.h"

namespace uking::behavior {

void AssassinBossBgmRegist::enter() {
#if BOTW_GUEST_LAYOUT
    u32 mgr = botw::abi::call<u32>(0x03519c78u);
    if (mgr)
        botw::abi::call<void>(0x03510cc4u, botw::guest_to_host<void>(mgr));
#endif
}

BOTW_EXPORT(0x029af8d0, &AssassinBossBgmRegist::enter);

} // namespace uking::behavior
