// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetIgnoreReboundDCCallback.h"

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

void SetIgnoreReboundDCCallback::destroy(SetIgnoreReboundDCCallback* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    auto* owner = static_cast<DamageCallbackOwnerView*>(static_cast<void*>(self->mCallback.mOwner));
    self->mCallback.mVtable = gptr<const void>::from_raw(0x101813d0u);
    if (owner) {
        const u32 unregister_fn = static_cast<u32>(owner->mVtable[0x64u / 4u]);
        botw::abi::call<void>(unregister_fn, owner, &self->mCallback);
    }
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SetIgnoreReboundDCCallback::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x0294f828u, static_cast<void*>(mActor), &mCallbackNode);
#endif
}

BOTW_EXPORT(0x029d69c8, &SetIgnoreReboundDCCallback::leave);

BOTW_EXPORT(0x029d6870, &SetIgnoreReboundDCCallback::destroy);

void SetIgnoreReboundDCCallback::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0294f720u, mActor.raw(), 1u, &mCallback);
    u8 flags = mReboundFlags;
    if (*mFlag0Param != 0)
        flags = static_cast<u8>(flags | 1u);
    else
        flags = static_cast<u8>(flags & ~1u);
    mReboundFlags = flags;
    if (*mFlag1Param != 0)
        flags = static_cast<u8>(flags | 2u);
    else
        flags = static_cast<u8>(flags & ~2u);
    mReboundFlags = flags;
    if (*mFlag2Param != 0)
        flags = static_cast<u8>(flags | 4u);
    else
        flags = static_cast<u8>(flags & ~4u);
    mReboundFlags = flags;
#endif
}

BOTW_EXPORT(0x029d68f4, &SetIgnoreReboundDCCallback::enter);

} // namespace uking::behavior
