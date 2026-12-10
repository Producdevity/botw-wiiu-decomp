// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetIsCalcSkipProhibited.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct CalcSkipView {
    BOTW_PAD(0x00, 0x10);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(CalcSkipView, mFlags, 0x10);

struct ActorCalcSkipView {
    BOTW_PAD(0x00, 0x3b0);
    gptr<CalcSkipView> mCtrl;
};
BOTW_CHECK_OFFSET(ActorCalcSkipView, mCtrl, 0x3b0);
#endif
} // namespace

void SetIsCalcSkipProhibited::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorCalcSkipView*>(static_cast<const void*>(mActor));
    CalcSkipView* ctrl = actor->mCtrl;
    if (!ctrl)
        return;
    ctrl->mFlags = static_cast<u32>(ctrl->mFlags) | 0x40u;
#endif
}

void SetIsCalcSkipProhibited::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorCalcSkipView*>(static_cast<const void*>(mActor));
    CalcSkipView* ctrl = actor->mCtrl;
    if (!ctrl)
        return;
    ctrl->mFlags = static_cast<u32>(ctrl->mFlags) & ~0x40u;
#endif
}

BOTW_EXPORT(0x029d72a0, &SetIsCalcSkipProhibited::enter);
BOTW_EXPORT(0x029d72c4, &SetIsCalcSkipProhibited::leave);

} // namespace uking::behavior
