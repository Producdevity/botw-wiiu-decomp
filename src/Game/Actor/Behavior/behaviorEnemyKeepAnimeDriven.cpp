// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorEnemyKeepAnimeDriven.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorModelBindView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mModelBind;
};
BOTW_CHECK_OFFSET(ActorModelBindView, mModelBind, 0x394);
#endif
} // namespace

void EnemyKeepAnimeDriven::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorModelBindView*>(static_cast<const void*>(mActor));
    void* model_bind = static_cast<void*>(actor->mModelBind);
    if (mIsActive == 0 || !model_bind)
        return;
    botw::abi::tail_call<void>(0x0370ea10u, model_bind);
#endif
}

BOTW_EXPORT(0x029b96b4, &EnemyKeepAnimeDriven::leave);

} // namespace uking::behavior
