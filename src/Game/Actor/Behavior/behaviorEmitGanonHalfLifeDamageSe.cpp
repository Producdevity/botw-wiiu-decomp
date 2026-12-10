// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorEmitGanonHalfLifeDamageSe.h"

namespace uking::behavior {

void EmitGanonHalfLifeDamageSe::enter() {
#if BOTW_GUEST_LAYOUT
    mIsBelowHalfLife = botw::abi::call<u8>(0x02475ae0u, static_cast<void*>(mActor), 0.5f);
#endif
}

BOTW_EXPORT(0x029b85a4, &EmitGanonHalfLifeDamageSe::enter);

void EmitGanonHalfLifeDamageSe::calc() {
#if BOTW_GUEST_LAYOUT
    const s32 below = botw::abi::call<s32>(0x02475ae0u, mActor.raw(), 0.5f);
    if (mIsBelowHalfLife == 0 && below != 0) {
        botw::GuestCString cs("DamageHalfLife");
        botw::abi::call<void>(0x0383e968u, mActor.raw(), cs.cstr(), 2u, 0u);
    }
    mIsBelowHalfLife = static_cast<u8>(below);
#endif
}

BOTW_EXPORT(0x029b85e0, &EmitGanonHalfLifeDamageSe::calc);

} // namespace uking::behavior
