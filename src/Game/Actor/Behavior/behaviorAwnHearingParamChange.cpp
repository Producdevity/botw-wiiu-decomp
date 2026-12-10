// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAwnHearingParamChange.h"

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

void AwnHearingParamChange::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorAwarenessView*>(static_cast<const void*>(mActor));
    if (auto* awareness = static_cast<void*>(actor->mAwareness))
        botw::abi::tail_call<void>(0x0317d0b4u, awareness, &mHearingParam, 1u);
#endif
}

BOTW_EXPORT(0x029b028c, &AwnHearingParamChange::leave);

} // namespace uking::behavior
