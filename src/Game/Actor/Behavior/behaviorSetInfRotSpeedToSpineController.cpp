// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetInfRotSpeedToSpineController.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct SpineActorView {
    BOTW_PAD(0x00, 0x3b4);
    gptr<void> mBoneCtrl;
};
BOTW_CHECK_OFFSET(SpineActorView, mBoneCtrl, 0x3b4);
#endif
} // namespace

void SetInfRotSpeedToSpineController::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const SpineActorView*>(static_cast<void*>(mActor));
    const u32 spine = botw::abi::call<u32>(0x03185930u, actor->mBoneCtrl.raw());
    if (spine == 0u)
        return;
    botw::abi::call<void>(0x0318f624u, spine, mSavedSpeed.raw());
    botw::abi::call<void>(0x0318f5b4u, spine, mSavedSpeed.raw());
    botw::GuestLocal<be<f32>> one(1.0f);
    botw::abi::call<void>(0x0318f55cu, spine, one.ptr());
#endif
}

namespace {
#if BOTW_GUEST_LAYOUT
struct SpineCtrlView {
    BOTW_PAD(0x00, 0x6c);
    be<f32> mDefaultRotSpeed;
    be<f32> mCurrentRotSpeed;
};
BOTW_CHECK_OFFSET(SpineCtrlView, mDefaultRotSpeed, 0x6c);
BOTW_CHECK_OFFSET(SpineCtrlView, mCurrentRotSpeed, 0x70);

struct ActorModelCtrlView {
    BOTW_PAD(0x00, 0x3b4);
    gptr<void> mModelCtrl;
};
BOTW_CHECK_OFFSET(ActorModelCtrlView, mModelCtrl, 0x3b4);
#endif
} // namespace

void SetInfRotSpeedToSpineController::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorModelCtrlView*>(static_cast<const void*>(mActor));
    if (auto* ctrl =
            botw::abi::call<SpineCtrlView*>(0x03185930u, static_cast<void*>(actor->mModelCtrl))) {
        botw::abi::call<void>(0x0318f6f4u, ctrl);
        botw::abi::call<void>(0x0318f694u, ctrl);
        ctrl->mCurrentRotSpeed = ctrl->mDefaultRotSpeed;
    }
#endif
}

BOTW_EXPORT(0x029d6db4, &SetInfRotSpeedToSpineController::leave);

BOTW_EXPORT(0x029d6d38, &SetInfRotSpeedToSpineController::enter);

} // namespace uking::behavior
