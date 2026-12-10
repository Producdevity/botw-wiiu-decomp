// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetWindForceScale.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct RigidBodyWindView {
    BOTW_PAD(0x00, 0x114);
    be<f32> mWindForceScale;
};
BOTW_CHECK_OFFSET(RigidBodyWindView, mWindForceScale, 0x114);
#endif
} // namespace

void SetWindForceScale::enter() {
#if BOTW_GUEST_LAYOUT
    if (auto* body =
            botw::abi::call<RigidBodyWindView*>(0x03799d7cu, static_cast<void*>(mActor), 0u))
        body->mWindForceScale = *mWindScaleParam;
#endif
}

BOTW_EXPORT(0x029da384, &SetWindForceScale::enter);

} // namespace uking::behavior
