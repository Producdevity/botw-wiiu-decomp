// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorUnderSelectedReactionNoAction.h"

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

void UnderSelectedReactionNoAction::destroy(UnderSelectedReactionNoAction* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    auto* owner = static_cast<DamageCallbackOwnerView*>(static_cast<void*>(self->mCallback.mOwner));
    self->mCallback.mVtable = gptr<const void>::from_raw(0x10184054u);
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

bool UnderSelectedReactionNoAction::init_() {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(0x029d4c98u, this) == 0)
        return false;
    mResolvedReaction = static_cast<s32>(*mReactionID) == 0 ? 29 : 0;
    return true;
#else
    return true;
#endif
}

void UnderSelectedReactionNoAction::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029d4d34u, this);
    getStaticParam(&mReactionID, "ReactionID");
#endif
}

BOTW_EXPORT(0x029e32f0, &UnderSelectedReactionNoAction::init_);
BOTW_EXPORT(0x029e3368, &UnderSelectedReactionNoAction::loadParams);

BOTW_EXPORT(0x029e3268, &UnderSelectedReactionNoAction::destroy);

} // namespace uking::behavior
