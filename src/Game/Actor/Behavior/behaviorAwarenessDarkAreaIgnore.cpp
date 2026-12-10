// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAwarenessDarkAreaIgnore.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct AwarenessView {
    BOTW_PAD(0x00, 0x26c);
    u8 mFlags;
};
BOTW_CHECK_OFFSET(AwarenessView, mFlags, 0x26c);

struct ActorAwarenessView {
    BOTW_PAD(0x00, 0x38c);
    gptr<AwarenessView> mAwareness;
};
BOTW_CHECK_OFFSET(ActorAwarenessView, mAwareness, 0x38c);
#endif
} // namespace

void AwarenessDarkAreaIgnore::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorAwarenessView*>(static_cast<const void*>(mActor));
    AwarenessView* awn = actor->mAwareness;
    if (!awn)
        return;
    awn->mFlags |= 0x08u;
#endif
}

void AwarenessDarkAreaIgnore::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorAwarenessView*>(static_cast<const void*>(mActor));
    AwarenessView* awn = actor->mAwareness;
    if (!awn)
        return;
    awn->mFlags &= static_cast<u8>(~0x08u);
#endif
}

BOTW_EXPORT(0x029afcf0, &AwarenessDarkAreaIgnore::enter);
BOTW_EXPORT(0x029afd14, &AwarenessDarkAreaIgnore::leave);

} // namespace uking::behavior
