// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetGuardJustDamageCallback.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct DamageCallbackOwnerView {
    BOTW_PAD(0x00, 0x1c);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(DamageCallbackOwnerView, mVtable, 0x1c);
#endif
} // namespace

void SetGuardJustDamageCallback::destroy(SetGuardJustDamageCallback* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    auto* owner = static_cast<DamageCallbackOwnerView*>(static_cast<void*>(self->mCallback.mOwner));
    self->mCallback.mVtable = gptr<const void>::from_raw(0x10180fdcu);
    if (owner) {
        const u32 unregister_fn = static_cast<u32>(owner->mVtable[0x64u / 4u]);
        botw::abi::call<void>(unregister_fn, owner, &self->mCallback);
    }
    botw::abi::call<void>(0x029d4c84u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

bool SetGuardJustDamageCallback::init_(sead::Heap* heap) {
    if (!Behavior::init_(heap))
        return false;
    mDamage = static_cast<s32>(*mDamageParam);
    return true;
}

void SetGuardJustDamageCallback::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029d4d34u, this);
    getStaticParam(&mDamageParam, "Damage");
#endif
}

BOTW_EXPORT(0x029d5d78, &SetGuardJustDamageCallback::init_);
BOTW_EXPORT(0x029d5dd4, &SetGuardJustDamageCallback::loadParams);

BOTW_EXPORT(0x029d5cf0, &SetGuardJustDamageCallback::destroy);

} // namespace uking::behavior
