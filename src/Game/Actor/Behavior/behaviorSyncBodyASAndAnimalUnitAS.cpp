// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSyncBodyASAndAnimalUnitAS.h"

namespace uking::behavior {

void SyncBodyASAndAnimalUnitAS::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x029e2234u, &mSyncData, this);
#endif
}

BOTW_EXPORT(0x029e25bc, &SyncBodyASAndAnimalUnitAS::loadParams);

void SyncBodyASAndAnimalUnitAS::destroy(SyncBodyASAndAnimalUnitAS* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    const u32 owner = self->mCallback.mOwner.raw();
    self->mCallback.mVtable = gptr<const void>::from_raw(0x10183de8u);
    if (owner != 0u)
        botw::abi::call<void>(0x02ae04a4u, owner, &self->mCallback);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

BOTW_EXPORT(0x029e23f4, &SyncBodyASAndAnimalUnitAS::destroy);

} // namespace uking::behavior
