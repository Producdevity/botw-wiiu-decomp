// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetLocalBoneOffsetRandom.h"

namespace uking::behavior {

void SetLocalBoneOffsetRandom::destroy(SetLocalBoneOffsetRandom* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    if (botw::host_to_guest(&self->mBoneOffsetNode) != 0u)
        botw::abi::call<void>(0x039883bcu, &self->mBoneName, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SetLocalBoneOffsetRandom::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x0379888cu, static_cast<void*>(mActor), &mBoneOffsetNode, 0);
#endif
}

void SetLocalBoneOffsetRandom::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x037988acu, static_cast<void*>(mActor), &mBoneOffsetNode);
#endif
}

BOTW_EXPORT(0x029d7aec, &SetLocalBoneOffsetRandom::destroy);
BOTW_EXPORT(0x029d7d70, &SetLocalBoneOffsetRandom::enter);
BOTW_EXPORT(0x029d7d88, &SetLocalBoneOffsetRandom::leave);

} // namespace uking::behavior
