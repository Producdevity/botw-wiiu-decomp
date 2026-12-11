// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorFootstepReactionChanger.h"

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

void FootstepReactionChanger::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorSoundView*>(static_cast<const void*>(mActor));
    botw::GuestLocal<be<s32>> reaction(static_cast<s32>(mReactionEnum));
    botw::GuestLocal<be<s32>> scale(static_cast<s32>(mScaleEnum));
    botw::abi::call<void>(0x0382ede4u, static_cast<void*>(actor->mSound->mFootstepCtrl),
                          reaction.ptr(), scale.ptr(), static_cast<s32>(*mChangeDuration));
#endif
}

BOTW_EXPORT(0x0329d134, &FootstepReactionChanger::enter);

void FootstepReactionChanger::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorSoundView*>(static_cast<const void*>(mActor));
    botw::abi::tail_call<void>(0x038311e0u, static_cast<void*>(actor->mSound->mFootstepCtrl));
#endif
}

BOTW_EXPORT(0x0329d184, &FootstepReactionChanger::leave);

void FootstepReactionChanger::loadParams() {
#if BOTW_GUEST_LAYOUT
    getStaticParam(&mChangeDuration, "ChangeDuration");
    getStaticParam(&mReactionType, "ReactionType");
    getStaticParam(&mScaleType, "ScaleType");
    mReactionEnum = botw::abi::call<s32>(0x0329d648u, this, &mReactionType);
    mScaleEnum = botw::abi::call<s32>(0x0329d970u, this, &mScaleType);
#endif
}

BOTW_EXPORT(0x0329d194, &FootstepReactionChanger::loadParams);

} // namespace uking::behavior
