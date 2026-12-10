// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorFootstepChanger.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct SoundComponentView {
    BOTW_PAD(0x00, 0x70);
    gptr<void> mFootstepCtrl;
};
BOTW_CHECK_OFFSET(SoundComponentView, mFootstepCtrl, 0x70);

struct ActorSoundView {
    BOTW_PAD(0x00, 0x398);
    gptr<SoundComponentView> mSound;
};
BOTW_CHECK_OFFSET(ActorSoundView, mSound, 0x398);
#endif
} // namespace

void FootstepChanger::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorSoundView*>(static_cast<const void*>(mActor));
    const SoundComponentView* sound = actor->mSound;
    if (!sound)
        return;
    void* footstep = static_cast<void*>(sound->mFootstepCtrl);
    if (!footstep)
        return;
    botw::abi::tail_call<void>(0x038308e4u, footstep);
#endif
}

BOTW_EXPORT(0x0329cf4c, &FootstepChanger::leave);

} // namespace uking::behavior
