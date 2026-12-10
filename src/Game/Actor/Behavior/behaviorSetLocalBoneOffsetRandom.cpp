// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetLocalBoneOffsetRandom.h"

namespace uking::behavior {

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

BOTW_EXPORT(0x029d7d70, &SetLocalBoneOffsetRandom::enter);
BOTW_EXPORT(0x029d7d88, &SetLocalBoneOffsetRandom::leave);

} // namespace uking::behavior
