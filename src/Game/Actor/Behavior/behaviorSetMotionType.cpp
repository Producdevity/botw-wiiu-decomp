// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetMotionType.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorPhysicsView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mPhysics;
};
BOTW_CHECK_OFFSET(ActorPhysicsView, mPhysics, 0xf4);
#endif
} // namespace

void SetMotionType::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorPhysicsView*>(static_cast<const void*>(mActor));
    void* phys = static_cast<void*>(actor->mPhysics);
    if (!phys)
        return;
    botw::abi::tail_call<void>(0x03489294u, phys, 1);
#endif
}

BOTW_EXPORT(0x029d7f4c, &SetMotionType::enter);

} // namespace uking::behavior
