// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetLocalBoneOffset.h"

namespace uking::behavior {

void SetLocalBoneOffset::destroy(SetLocalBoneOffset* self, u32 flags) {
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

bool SetLocalBoneOffset::init_(sead::Heap*) {
#if BOTW_GUEST_LAYOUT
    auto* rot = static_cast<const void*>(mRotParam);
    auto* offset = static_cast<const void*>(mOffsetParam);
    botw::abi::call<void>(0x03124a4cu, &mBoneOffsetNode, &mBoneNameParam);
    botw::abi::call<void>(0x02000afcu, &mOffsetVec, offset, rot);
#endif
    return true;
}

void SetLocalBoneOffset::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x0379888cu, static_cast<void*>(mActor), &mBoneOffsetNode, 0);
#endif
}

void SetLocalBoneOffset::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x037988acu, static_cast<void*>(mActor), &mBoneOffsetNode);
#endif
}

BOTW_EXPORT(0x029d784c, &SetLocalBoneOffset::destroy);
BOTW_EXPORT(0x029d78a8, &SetLocalBoneOffset::init_);
BOTW_EXPORT(0x029d7908, &SetLocalBoneOffset::enter);
BOTW_EXPORT(0x029d7920, &SetLocalBoneOffset::leave);

} // namespace uking::behavior
