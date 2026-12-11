// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAddRigidBodyToWorld.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ModelUnitView {
    BOTW_PAD(0x00, 0x2b0);
    u8 mAnimTarget[4];
    gptr<const be<u32>> mAnimVtable;
};
BOTW_CHECK_OFFSET(ModelUnitView, mAnimTarget, 0x2b0);
BOTW_CHECK_OFFSET(ModelUnitView, mAnimVtable, 0x2b4);

struct ModelHolderView {
    BOTW_PAD(0x00, 0x68);
    gptr<ModelUnitView> mUnit;
};
BOTW_CHECK_OFFSET(ModelHolderView, mUnit, 0x68);

struct PhysicsActorView {
    BOTW_PAD(0x00, 0x39c);
    gptr<ModelHolderView> mModel;
    gptr<void> mPhysics;
};
BOTW_CHECK_OFFSET(PhysicsActorView, mModel, 0x39c);
BOTW_CHECK_OFFSET(PhysicsActorView, mPhysics, 0x3a0);
#endif
} // namespace

void AddRigidBodyToWorld::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const PhysicsActorView*>(static_cast<void*>(mActor));
    mIsAdded = 0;
    auto* physics = static_cast<void*>(actor->mPhysics);
    if (!physics)
        return;
    auto* body = botw::abi::call<void*>(0x034bcbbcu, physics, &mBodyName);
    if (body) {
        botw::abi::call<void>(0x034a9ae0u, body);
        if (*mResetMotionParam != 0)
            botw::abi::call<void>(0x034c4060u, physics, 0u);
        mIsAdded = 1;
        return;
    }
    const auto* actor_after = reinterpret_cast<const PhysicsActorView*>(static_cast<void*>(mActor));
    auto* unit = static_cast<ModelUnitView*>(actor_after->mModel->mUnit);
    const u32 notify_fn = static_cast<u32>(unit->mAnimVtable[0x1cu / 4u]);
    botw::abi::call<void>(notify_fn, &unit->mAnimTarget[0]);
#endif
}

void AddRigidBodyToWorld::leave() {
#if BOTW_GUEST_LAYOUT
    if (mIsAdded == 0)
        return;
    const auto* actor = reinterpret_cast<const PhysicsActorView*>(static_cast<void*>(mActor));
    auto* physics = static_cast<void*>(actor->mPhysics);
    if (physics) {
        auto* body = botw::abi::call<void*>(0x034bcbbcu, physics, &mBodyName);
        if (body) {
            botw::abi::call<void>(0x034a9b38u, body);
            if (*mResetMotionParam != 0)
                botw::abi::call<void>(0x034c4118u, physics);
        }
    }
    mIsAdded = 0;
#endif
}

BOTW_EXPORT(0x029ad4d0, &AddRigidBodyToWorld::enter);
BOTW_EXPORT(0x029ad590, &AddRigidBodyToWorld::leave);

} // namespace uking::behavior
