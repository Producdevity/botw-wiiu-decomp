// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetStaticSystemGroupHandler.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct PhysicsComponentView {
    BOTW_PAD(0x00, 0xd0);
    gptr<void> mDefaultHandlerA;
    gptr<void> mDefaultHandlerB;
};
BOTW_CHECK_OFFSET(PhysicsComponentView, mDefaultHandlerA, 0xd0);
BOTW_CHECK_OFFSET(PhysicsComponentView, mDefaultHandlerB, 0xd4);

struct ActorPhysicsView {
    BOTW_PAD(0x00, 0x3a0);
    gptr<PhysicsComponentView> mPhysics;
};
BOTW_CHECK_OFFSET(ActorPhysicsView, mPhysics, 0x3a0);
#endif
} // namespace

void SetStaticSystemGroupHandler::enter() {
#if BOTW_GUEST_LAYOUT
    void* handler = botw::abi::call<void*>(0x029d9700u, this);
    if (!handler)
        return;
    const auto* actor = reinterpret_cast<const ActorPhysicsView*>(static_cast<const void*>(mActor));
    if (auto* physics = static_cast<void*>(actor->mPhysics))
        botw::abi::call<void>(0x034c44a4u, physics, handler);
#endif
}

void SetStaticSystemGroupHandler::leave() {
#if BOTW_GUEST_LAYOUT
    if (*mResetOnLeave == 0)
        return;
    const auto* actor = reinterpret_cast<const ActorPhysicsView*>(static_cast<const void*>(mActor));
    PhysicsComponentView* physics = actor->mPhysics;
    if (!physics)
        return;
    botw::abi::call<void>(0x034c44a4u, physics, static_cast<void*>(physics->mDefaultHandlerA));
    botw::abi::call<void>(0x034c44a4u, physics, static_cast<void*>(physics->mDefaultHandlerB));
#endif
}

BOTW_EXPORT(0x029d975c, &SetStaticSystemGroupHandler::enter);
BOTW_EXPORT(0x029d97a8, &SetStaticSystemGroupHandler::leave);

} // namespace uking::behavior
