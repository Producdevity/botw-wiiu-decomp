// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorFootstepSilencer.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct FootstepCtrlView {
    BOTW_PAD(0x00, 0x14);
    be<u16> mFlags;
};
BOTW_CHECK_OFFSET(FootstepCtrlView, mFlags, 0x14);

struct SoundHolderView {
    BOTW_PAD(0x00, 0x70);
    gptr<FootstepCtrlView> mFootstep;
};
BOTW_CHECK_OFFSET(SoundHolderView, mFootstep, 0x70);

struct ActorFootstepView {
    BOTW_PAD(0x00, 0x398);
    gptr<SoundHolderView> mSound;
};
BOTW_CHECK_OFFSET(ActorFootstepView, mSound, 0x398);
#endif
} // namespace

void FootstepSilencer::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorFootstepView*>(static_cast<const void*>(mActor));
    SoundHolderView* sound = actor->mSound;
    if (!sound)
        return;
    FootstepCtrlView* footstep = sound->mFootstep;
    if (!footstep)
        return;
    footstep->mFlags = static_cast<u16>(static_cast<u16>(footstep->mFlags) | 0x10u);
#endif
}

void FootstepSilencer::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorFootstepView*>(static_cast<const void*>(mActor));
    SoundHolderView* sound = actor->mSound;
    if (!sound)
        return;
    FootstepCtrlView* footstep = sound->mFootstep;
    if (!footstep)
        return;
    footstep->mFlags = static_cast<u16>(static_cast<u16>(footstep->mFlags) & ~0x10u);
#endif
}

BOTW_EXPORT(0x0329dd18, &FootstepSilencer::enter);
BOTW_EXPORT(0x0329dd48, &FootstepSilencer::leave);

} // namespace uking::behavior
