// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetBoneControlNoSlow.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorBoneCtrlView {
    BOTW_PAD(0x00, 0x3b4);
    gptr<void> mBoneCtrl;
};
BOTW_CHECK_OFFSET(ActorBoneCtrlView, mBoneCtrl, 0x3b4);
#endif
} // namespace

void SetBoneControlNoSlow::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorBoneCtrlView*>(static_cast<const void*>(mActor));
    void* bone_ctrl = static_cast<void*>(actor->mBoneCtrl);
    if (!bone_ctrl)
        return;
    botw::abi::tail_call<void>(0x0318560cu, bone_ctrl, 1.0f);
#endif
}

BOTW_EXPORT(0x029d465c, &SetBoneControlNoSlow::leave);

} // namespace uking::behavior
