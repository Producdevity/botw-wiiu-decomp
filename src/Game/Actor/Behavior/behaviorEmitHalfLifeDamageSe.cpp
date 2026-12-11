// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorEmitHalfLifeDamageSe.h"

namespace uking::behavior {

void EmitHalfLifeDamageSe::enter() {
#if BOTW_GUEST_LAYOUT
    mIsBelowHalfLife = botw::abi::call<u8>(0x02b7a89cu, static_cast<void*>(mActor), 0.5f);
#endif
}

BOTW_EXPORT(0x029b8930, &EmitHalfLifeDamageSe::enter);

void EmitHalfLifeDamageSe::calc() {
#if BOTW_GUEST_LAYOUT
    const s32 below = botw::abi::call<s32>(0x02b7a89cu, mActor.raw(), 0.5f);
    if (mIsBelowHalfLife == 0 && below != 0) {
        botw::GuestCString cs("DamageHalfLife");
        botw::abi::call<void>(0x0383e968u, mActor.raw(), cs.cstr(), 2u, 0u);
    }
    mIsBelowHalfLife = static_cast<u8>(below);
#endif
}

BOTW_EXPORT(0x029b896c, &EmitHalfLifeDamageSe::calc);

} // namespace uking::behavior
