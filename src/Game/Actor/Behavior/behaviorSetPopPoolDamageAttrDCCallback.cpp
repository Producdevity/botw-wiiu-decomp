// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetPopPoolDamageAttrDCCallback.h"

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

void SetPopPoolDamageAttrDCCallback::destroy(SetPopPoolDamageAttrDCCallback* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    auto* owner = static_cast<DamageCallbackOwnerView*>(static_cast<void*>(self->mCallback.mOwner));
    self->mCallback.mVtable = gptr<const void>::from_raw(0x10181d84u);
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

void SetPopPoolDamageAttrDCCallback::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029d4d34u, this);
    callParamLookup(&mAttrParamA, kGetStaticParamInt, "AttrForSmall");
    callParamLookup(&mAttrParamB, kGetStaticParamInt, "AttrForFinish");
#endif
}

void SetPopPoolDamageAttrDCCallback::enter() {
#if BOTW_GUEST_LAYOUT
    mResolvedAttrA = botw::abi::call<u32>(0x029d8b80u, this, static_cast<u32>(*mAttrParamA));
    mResolvedAttrB = botw::abi::call<u32>(0x029d8b80u, this, static_cast<u32>(*mAttrParamB));
    botw::abi::call<void>(0x029d4ca0u, this);
#endif
}

BOTW_EXPORT(0x029d8b9c, &SetPopPoolDamageAttrDCCallback::enter);

BOTW_EXPORT(0x029d8af4, &SetPopPoolDamageAttrDCCallback::destroy);
BOTW_EXPORT(0x029d8bf0, &SetPopPoolDamageAttrDCCallback::loadParams);

} // namespace uking::behavior
