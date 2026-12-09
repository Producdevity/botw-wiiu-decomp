// Verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorBeastGanonBgmStop.h"

namespace uking::behavior {

void BeastGanonBgmStop::enter() {
#if BOTW_GUEST_LAYOUT
    u32 mgr = botw::abi::call<u32>(0x0351a08cu);
    if (mgr) {
        f32 fade = *botw::guest_to_host<be<f32>>(0x101793b0u);
        botw::abi::call<void>(0x0353427cu, botw::guest_to_host<void>(mgr), fade);
    }
#endif
}

BOTW_EXPORT(0x029b0820, &BeastGanonBgmStop::enter);

} // namespace uking::behavior
