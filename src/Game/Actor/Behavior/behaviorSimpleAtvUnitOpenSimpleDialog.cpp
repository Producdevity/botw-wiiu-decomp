// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpenSimpleDialog.h"

namespace uking::behavior {

void SimpleAtvUnitOpenSimpleDialog::enter() {
#if BOTW_GUEST_LAYOUT
    if (mIsOpened != 0)
        return;
    const auto* vtbl = reinterpret_cast<const be<u32>*>(static_cast<const void*>(mVtable));
    const u32 fn = static_cast<u32>(vtbl[0x84u / 4u]);
    botw::abi::call<void>(fn, this);
#endif
}

BOTW_EXPORT(0x029dd1dc, &SimpleAtvUnitOpenSimpleDialog::enter);

void SimpleAtvUnitOpenSimpleDialog::calc() {
#if BOTW_GUEST_LAYOUT
    const auto* vtable = static_cast<const be<u32>*>(static_cast<const void*>(mVtable));
    const u32 check_fn = static_cast<u32>(vtable[0x7cu / 4u]);
    if (botw::abi::call<s32>(check_fn, this) != 0)
        return;
    if (mIsOpened != 0 || mIsReady != 0)
        return;
    if (static_cast<f32>(mWaitTimer) > 0.0f)
        botw::abi::call<void>(0x0379241cu, &mWaitTimer, -1.0f);
    else
        botw::abi::call<void>(0x029dd1f8u, this);
#endif
}

BOTW_EXPORT(0x029dd380, &SimpleAtvUnitOpenSimpleDialog::calc);

SimpleAtvUnitOpenSimpleDialog*
SimpleAtvUnitOpenSimpleDialog::construct(SimpleAtvUnitOpenSimpleDialog* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<SimpleAtvUnitOpenSimpleDialog*>(
            kOperatorNew, static_cast<u32>(sizeof(SimpleAtvUnitOpenSimpleDialog)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x10182e40u);
        for (s32 i = 0; i < 5; ++i)
            self->mParams[i] = gptr<void>::from_raw(0u);
        self->mStrA.mStringTop = gptr<const char>::from_raw(0x10263a00u);
        self->mStrA.mVtable = gptr<const void>::from_raw(0x10263910u);
        self->mStrB.mStringTop = gptr<const char>::from_raw(0x10263a00u);
        self->mStrB.mVtable = gptr<const void>::from_raw(0x10263910u);
        self->mState38 = 0u;
        self->mState3c = 0u;
        self->mWaitTimer = 0.0f;
        self->mIsReady = 0;
        self->mIsOpened = 0;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029dce50, &SimpleAtvUnitOpenSimpleDialog::construct);

} // namespace uking::behavior
