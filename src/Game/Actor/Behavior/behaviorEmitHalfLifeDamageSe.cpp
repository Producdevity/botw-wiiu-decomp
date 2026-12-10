// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorEmitHalfLifeDamageSe.h"

namespace uking::behavior {

void EmitHalfLifeDamageSe::enter() {
#if BOTW_GUEST_LAYOUT
    mIsBelowHalfLife = botw::abi::call<u8>(0x02b7a89cu, static_cast<void*>(mActor), 0.5f);
#endif
}

BOTW_EXPORT(0x029b8930, &EmitHalfLifeDamageSe::enter);

} // namespace uking::behavior
