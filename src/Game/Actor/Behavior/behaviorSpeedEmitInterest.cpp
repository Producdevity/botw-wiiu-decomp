// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSpeedEmitInterest.h"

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

struct ActorSpeedInterestView {
    BOTW_PAD(0x00, 0x25c);
    be<f32> mVelocity[3];
    BOTW_PAD(0x268, 0x120);
    gptr<InterestCtrlView> mInterestCtrl;
};
BOTW_CHECK_OFFSET(ActorSpeedInterestView, mVelocity, 0x25c);
BOTW_CHECK_OFFSET(ActorSpeedInterestView, mInterestCtrl, 0x388);
#endif
} // namespace

void SpeedEmitInterest::calc() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorSpeedInterestView*>(static_cast<void*>(mActor));
    const f32 speed = botw::abi::call<f32>(0x03c6fcf0u, &actor->mVelocity);
    if (!(speed > static_cast<f32>(*mSpeedThreshold)))
        return;
    InterestCtrlView* ctrl = actor->mInterestCtrl;
    const s32 priority = static_cast<s32>(*mPriority);
    const u32 mask = static_cast<u32>(*mInterestMask);
    if (priority > static_cast<s32>(ctrl->mPriority))
        ctrl->mPriority = priority;
    ctrl->mFlags = static_cast<u32>(ctrl->mFlags) | mask;
#endif
}

BOTW_EXPORT(0x029de248, &SpeedEmitInterest::calc);

} // namespace uking::behavior
