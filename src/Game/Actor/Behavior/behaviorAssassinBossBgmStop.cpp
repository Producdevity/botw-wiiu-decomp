// Verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAssassinBossBgmStop.h"

namespace uking::behavior {

void AssassinBossBgmStop::enter() {
#if BOTW_GUEST_LAYOUT
    u32 mgr = botw::abi::call<u32>(0x03519c78u);
    if (mgr)
        botw::abi::call<void>(0x035106ecu, botw::guest_to_host<void>(mgr));
#endif
}

BOTW_EXPORT(0x029af9cc, &AssassinBossBgmStop::enter);

} // namespace uking::behavior
