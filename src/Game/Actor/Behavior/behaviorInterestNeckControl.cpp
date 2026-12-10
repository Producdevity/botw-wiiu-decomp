// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorInterestNeckControl.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorNeckStateView {
    BOTW_PAD(0x00, 0xfc);
    be<u32> mDeleteState;
    BOTW_PAD(0x100, 0x3fc);
    gptr<const be<u32>> mFlagsPtr;
};
BOTW_CHECK_OFFSET(ActorNeckStateView, mDeleteState, 0xfc);
BOTW_CHECK_OFFSET(ActorNeckStateView, mFlagsPtr, 0x4fc);
#endif
} // namespace

void InterestNeckControl::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorNeckStateView*>(static_cast<void*>(mActor));
    if (!actor)
        return;
    if (static_cast<u32>(actor->mDeleteState) != 0)
        return;
    if (const be<u32>* flags = actor->mFlagsPtr) {
        if ((static_cast<u32>(*flags) & (1u << 17)) != 0u)
            return;
    }
    botw::abi::tail_call<void>(0x02950880u, actor);
#endif
}

BOTW_EXPORT(0x029c36a4, &InterestNeckControl::leave);

} // namespace uking::behavior
