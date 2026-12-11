// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorEmitInterest.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct InterestCtrlView {
    BOTW_PAD(0x00, 0x48);
    be<u32> mFlags;
    be<s32> mPriority;
};
BOTW_CHECK_OFFSET(InterestCtrlView, mFlags, 0x48);
BOTW_CHECK_OFFSET(InterestCtrlView, mPriority, 0x4c);

struct ActorInterestView {
    BOTW_PAD(0x00, 0x388);
    gptr<InterestCtrlView> mInterestCtrl;
};
BOTW_CHECK_OFFSET(ActorInterestView, mInterestCtrl, 0x388);
#endif
} // namespace

void EmitInterest::calc() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorInterestView*>(static_cast<const void*>(mActor));
    InterestCtrlView* ctrl = actor->mInterestCtrl;
    if (!ctrl)
        return;
    const s32 priority = static_cast<s32>(*mPriority);
    const u32 mask = static_cast<u32>(*mInterestMask);
    if (priority > static_cast<s32>(ctrl->mPriority))
        ctrl->mPriority = priority;
    ctrl->mFlags = static_cast<u32>(ctrl->mFlags) | mask;
#endif
}

BOTW_EXPORT(0x029b8aec, &EmitInterest::calc);

} // namespace uking::behavior
