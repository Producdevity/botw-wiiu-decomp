// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetBasicThrownEnemyDCCallback.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ThrownDamageOwnerView {
    BOTW_PAD(0x00, 0x1c);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(ThrownDamageOwnerView, mVtable, 0x1c);

void unregisterCallback(SetBasicThrownEnemyDCCallback::DamageCallback* cb) {
    auto* owner = static_cast<ThrownDamageOwnerView*>(static_cast<void*>(cb->mOwner));
    cb->mVtable = gptr<const void>::from_raw(0x10180734u);
    if (owner) {
        const u32 unregister_fn = static_cast<u32>(owner->mVtable[0x64u / 4u]);
        botw::abi::call<void>(unregister_fn, owner, cb);
    }
}
#endif
} // namespace

void SetBasicThrownEnemyDCCallback::destroy(SetBasicThrownEnemyDCCallback* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    unregisterCallback(&self->mCbC);
    unregisterCallback(&self->mCbB);
    unregisterCallback(&self->mCbA);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SetBasicThrownEnemyDCCallback::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0294f720u, static_cast<void*>(mActor), 4u, &mCallbackA);
    botw::abi::call<void>(0x0294f720u, static_cast<void*>(mActor), 1u, &mCallbackB);
    botw::abi::call<void>(0x0294f720u, static_cast<void*>(mActor), 3u, &mCallbackC);
#endif
}

void SetBasicThrownEnemyDCCallback::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0294f828u, static_cast<void*>(mActor), &mCallbackA);
    botw::abi::call<void>(0x0294f828u, static_cast<void*>(mActor), &mCallbackB);
    botw::abi::call<void>(0x0294f828u, static_cast<void*>(mActor), &mCallbackC);
#endif
}

BOTW_EXPORT(0x029d4110, &SetBasicThrownEnemyDCCallback::enter);
BOTW_EXPORT(0x029d416c, &SetBasicThrownEnemyDCCallback::leave);

BOTW_EXPORT(0x029d402c, &SetBasicThrownEnemyDCCallback::destroy);

} // namespace uking::behavior
