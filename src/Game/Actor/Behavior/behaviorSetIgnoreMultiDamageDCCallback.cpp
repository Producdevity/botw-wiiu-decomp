// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetIgnoreMultiDamageDCCallback.h"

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

void SetIgnoreMultiDamageDCCallback::destroy(SetIgnoreMultiDamageDCCallback* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    auto* owner = static_cast<DamageCallbackOwnerView*>(static_cast<void*>(self->mCallback.mOwner));
    self->mCallback.mVtable = gptr<const void>::from_raw(0x101812bcu);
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

BOTW_EXPORT(0x029d63f8, &SetIgnoreMultiDamageDCCallback::destroy);

bool SetIgnoreMultiDamageDCCallback::init_(void* heap) {
#if BOTW_GUEST_LAYOUT
    if (!botw::abi::call<bool>(0x029d4c98u, this, heap))
        return false;

    u8 mask = mEnableMask;
    mask =
        (*mEnableCritical != 0u) ? static_cast<u8>(mask | 0x01u) : static_cast<u8>(mask & ~0x01u);
    mask =
        (*mEnableSmallHit != 0u) ? static_cast<u8>(mask | 0x02u) : static_cast<u8>(mask & ~0x02u);
    mask =
        (*mEnableMiddleHit != 0u) ? static_cast<u8>(mask | 0x04u) : static_cast<u8>(mask & ~0x04u);
    mask =
        (*mEnableLargeHit != 0u) ? static_cast<u8>(mask | 0x08u) : static_cast<u8>(mask & ~0x08u);
    mask = (*mEnableBlowOff != 0u) ? static_cast<u8>(mask | 0x10u) : static_cast<u8>(mask & ~0x10u);
    mask = (*mEnableGust != 0u) ? static_cast<u8>(mask | 0x20u) : static_cast<u8>(mask & ~0x20u);
    mEnableMask = mask;
    return true;
#else
    (void)heap;
    return false;
#endif
}

BOTW_EXPORT(0x029d6480, &SetIgnoreMultiDamageDCCallback::init_);

void SetIgnoreMultiDamageDCCallback::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029d4d34u, this);
    callParamLookup(&mEnableCritical, kGetStaticParamBool, "EnableCritical");
    callParamLookup(&mEnableSmallHit, kGetStaticParamBool, "EnableSmallHit");
    callParamLookup(&mEnableMiddleHit, kGetStaticParamBool, "EnableMiddleHit");
    callParamLookup(&mEnableLargeHit, kGetStaticParamBool, "EnableLargeHit");
    callParamLookup(&mEnableBlowOff, kGetStaticParamBool, "EnableBlowOff");
    callParamLookup(&mEnableGust, kGetStaticParamBool, "EnableGust");
#endif
}

BOTW_EXPORT(0x029d6604, &SetIgnoreMultiDamageDCCallback::loadParams);

} // namespace uking::behavior
