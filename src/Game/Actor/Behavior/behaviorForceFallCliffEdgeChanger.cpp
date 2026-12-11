// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorForceFallCliffEdgeChanger.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct CharacterCtrlView {
    BOTW_PAD(0x00, 0xe8);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(CharacterCtrlView, mFlags, 0xe8);
#endif
} // namespace

void ForceFallCliffEdgeChanger::enter() {
#if BOTW_GUEST_LAYOUT
    auto* ctrl = botw::abi::call<CharacterCtrlView*>(0x037966a8u, mActor.raw());
    if (!ctrl)
        return;
    mPrevForceFall = static_cast<u8>((static_cast<u32>(ctrl->mFlags) >> 14) & 1u);
    if (*mEnableForceFall != 0)
        ctrl->mFlags = static_cast<u32>(ctrl->mFlags) | 0x4000u;
    else
        ctrl->mFlags = static_cast<u32>(ctrl->mFlags) & ~0x4000u;
#endif
}

void ForceFallCliffEdgeChanger::leave() {
#if BOTW_GUEST_LAYOUT
    auto* ctrl = botw::abi::call<CharacterCtrlView*>(0x037966a8u, static_cast<void*>(mActor));
    if (!ctrl)
        return;
    if (mPrevForceFall != 0)
        ctrl->mFlags = static_cast<u32>(ctrl->mFlags) | 0x4000u;
    else
        ctrl->mFlags = static_cast<u32>(ctrl->mFlags) & ~0x4000u;
#endif
}

BOTW_EXPORT(0x029bbc70, &ForceFallCliffEdgeChanger::leave);

BOTW_EXPORT(0x029bbbf0, &ForceFallCliffEdgeChanger::enter);

} // namespace uking::behavior
