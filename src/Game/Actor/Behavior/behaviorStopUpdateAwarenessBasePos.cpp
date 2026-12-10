// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorStopUpdateAwarenessBasePos.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct AwarenessBaseView {
    BOTW_PAD(0x00, 0x26c);
    u8 mFlags;
};
BOTW_CHECK_OFFSET(AwarenessBaseView, mFlags, 0x26c);

struct ActorAwarenessBaseView {
    BOTW_PAD(0x00, 0x38c);
    gptr<AwarenessBaseView> mAwareness;
};
BOTW_CHECK_OFFSET(ActorAwarenessBaseView, mAwareness, 0x38c);
#endif
} // namespace

void StopUpdateAwarenessBasePos::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorAwarenessBaseView*>(static_cast<const void*>(mActor));
    AwarenessBaseView* awn = actor->mAwareness;
    if (!awn)
        return;
    awn->mFlags |= 0x10u;
#endif
}

void StopUpdateAwarenessBasePos::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorAwarenessBaseView*>(static_cast<const void*>(mActor));
    AwarenessBaseView* awn = actor->mAwareness;
    if (!awn)
        return;
    awn->mFlags &= static_cast<u8>(~0x10u);
#endif
}

BOTW_EXPORT(0x029ded0c, &StopUpdateAwarenessBasePos::enter);
BOTW_EXPORT(0x029ded30, &StopUpdateAwarenessBasePos::leave);

} // namespace uking::behavior
