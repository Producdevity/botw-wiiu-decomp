// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetInfRotSpeedToSpineController.h"

namespace uking::behavior {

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

} // namespace uking::behavior
