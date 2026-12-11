// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorFootstepChanger.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct AudioCtrlView {
    BOTW_PAD(0x00, 0x70);
    gptr<void> mFootstepCtrl;
};
BOTW_CHECK_OFFSET(AudioCtrlView, mFootstepCtrl, 0x70);

struct FootstepActorView {
    BOTW_PAD(0x00, 0x398);
    gptr<AudioCtrlView> mAudioCtrl;
};
BOTW_CHECK_OFFSET(FootstepActorView, mAudioCtrl, 0x398);
#endif
} // namespace

void FootstepChanger::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const FootstepActorView*>(static_cast<void*>(mActor));
    const auto* audio = static_cast<const AudioCtrlView*>(actor->mAudioCtrl);
    if (!audio)
        return;
    const u32 footstep = audio->mFootstepCtrl.raw();
    if (footstep == 0u)
        return;
    const auto* str_vtbl =
        static_cast<const be<u32>*>(static_cast<const void*>(mFootstepName.mVtable));
    const u32 term_fn = static_cast<u32>(str_vtbl[0x1cu / 4u]);
    botw::abi::call<void>(term_fn, &mFootstepName);
    const s32 duration = static_cast<s16>(static_cast<s32>(*mDurationParam));
    botw::abi::call<void>(0x038327e4u, footstep, mFootstepName.mStringTop.raw(), duration);
#endif
}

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

BOTW_EXPORT(0x0329ced4, &FootstepChanger::enter);

} // namespace uking::behavior
