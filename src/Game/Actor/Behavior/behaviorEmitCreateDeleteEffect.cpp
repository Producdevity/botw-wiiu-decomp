// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorEmitCreateDeleteEffect.h"

namespace uking::behavior {

void EmitCreateDeleteEffect::enter() {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(0x03797790u, mActor.raw(), 53u) == 0)
        return;
    if (mKeyName.cstr()[0] == '\0')
        return;
    const auto* vtable = static_cast<const be<u32>*>(static_cast<const void*>(mKeyName.mVtable));
    const u32 term_fn = static_cast<u32>(vtable[0x1cu / 4u]);
    botw::abi::call<void>(term_fn, &mKeyName);
    botw::abi::call<void>(0x0383e968u, mActor.raw(), mKeyName.mStringTop.raw(), 2u, 0u);
#endif
}

void EmitCreateDeleteEffect::calc() {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(0x03797790u, mActor.raw(), 54u) == 0)
        return;
    if (mKeyName.cstr()[0] == '\0')
        return;
    const auto* vtable = static_cast<const be<u32>*>(static_cast<const void*>(mKeyName.mVtable));
    const u32 term_fn = static_cast<u32>(vtable[0x1cu / 4u]);
    botw::abi::call<void>(term_fn, &mKeyName);
    botw::abi::call<void>(0x0383e968u, mActor.raw(), mKeyName.mStringTop.raw(), 2u, 0u);
#endif
}

BOTW_EXPORT(0x029b8380, &EmitCreateDeleteEffect::enter);
BOTW_EXPORT(0x029b83fc, &EmitCreateDeleteEffect::calc);

} // namespace uking::behavior
