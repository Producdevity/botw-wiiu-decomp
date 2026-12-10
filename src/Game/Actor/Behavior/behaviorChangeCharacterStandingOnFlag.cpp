// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorChangeCharacterStandingOnFlag.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct CharacterCtrlView {
    BOTW_PAD(0x00, 0x50);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(CharacterCtrlView, mFlags, 0x50);

struct StandingActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<CharacterCtrlView> mCharCtrl;
    BOTW_PAD(0xf8, 0x17c);
    be<f32> mHeight;
};
BOTW_CHECK_OFFSET(StandingActorView, mCharCtrl, 0xf4);
BOTW_CHECK_OFFSET(StandingActorView, mHeight, 0x274);
#endif
} // namespace

void ChangeCharacterStandingOnFlag::calc() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const StandingActorView*>(static_cast<void*>(mActor));
    auto* ctrl = static_cast<CharacterCtrlView*>(actor->mCharCtrl);
    if (!ctrl)
        return;
    if (!(static_cast<f32>(actor->mHeight) < static_cast<f32>(*mHeightThreshold)))
        return;
    constexpr u32 kStandingOnFlag = 0x10000000u;
    if ((*mDisableStandingOn ^ 1u) != 0u)
        ctrl->mFlags = static_cast<u32>(ctrl->mFlags) | kStandingOnFlag;
    else
        ctrl->mFlags = static_cast<u32>(ctrl->mFlags) & ~kStandingOnFlag;
#endif
}

BOTW_EXPORT(0x029b33c8, &ChangeCharacterStandingOnFlag::calc);

} // namespace uking::behavior
