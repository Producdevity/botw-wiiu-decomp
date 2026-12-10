// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAwarenessScaleByASEvent.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorAwarenessView {
    BOTW_PAD(0x00, 0x38c);
    gptr<void> mAwareness;
};
BOTW_CHECK_OFFSET(ActorAwarenessView, mAwareness, 0x38c);
#endif
} // namespace

void AwarenessScaleByASEvent::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorAwarenessView*>(static_cast<const void*>(mActor));
    if (auto* awareness = static_cast<void*>(actor->mAwareness))
        botw::abi::tail_call<void>(0x0317f94cu, awareness, 1.0f);
#endif
}

BOTW_EXPORT(0x0329cd98, &AwarenessScaleByASEvent::leave);

} // namespace uking::behavior
