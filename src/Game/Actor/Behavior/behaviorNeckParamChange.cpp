// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorNeckParamChange.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorModelCtrlView {
    BOTW_PAD(0x00, 0x3b4);
    gptr<void> mModelCtrl;
};
BOTW_CHECK_OFFSET(ActorModelCtrlView, mModelCtrl, 0x3b4);
#endif
} // namespace

void NeckParamChange::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorModelCtrlView*>(static_cast<const void*>(mActor));
    void* spine_ctrl = botw::abi::call<void*>(0x03185930u, static_cast<void*>(actor->mModelCtrl));
    botw::abi::call<void>(0x029c7048u, &mSavedParam, spine_ctrl);
#endif
}

BOTW_EXPORT(0x029c70f8, &NeckParamChange::leave);

} // namespace uking::behavior
