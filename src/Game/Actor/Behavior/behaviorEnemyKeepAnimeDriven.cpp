// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorEnemyKeepAnimeDriven.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ModelBindView {
    BOTW_PAD(0x00, 0x0c);
    be<s16> mIndexC;
    be<s16> mIndexE;
};
BOTW_CHECK_OFFSET(ModelBindView, mIndexC, 0x0c);
BOTW_CHECK_OFFSET(ModelBindView, mIndexE, 0x0e);

struct ActorModelBindView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0x2a8);
    gptr<ModelBindView> mModelBind;
    BOTW_PAD(0x398, 0x674);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(ActorModelBindView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(ActorModelBindView, mModelBind, 0x394);
BOTW_CHECK_OFFSET(ActorModelBindView, mFlags, 0xa0c);
#endif
} // namespace

void EnemyKeepAnimeDriven::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorModelBindView*>(static_cast<void*>(mActor));
    mIsActive = 0u;
    auto* model_bind = static_cast<ModelBindView*>(actor->mModelBind);
    if (!model_bind)
        return;
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017b9d0u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
        return;
    if ((static_cast<u32>(actor->mFlags) & 0x00100000u) == 0u)
        return;
    if (static_cast<s16>(model_bind->mIndexC) == -1 ||
        static_cast<s16>(model_bind->mIndexE) == -1) {
        botw::abi::call<void>(0x0370e85cu, model_bind, &mASName);
        mIsActive = 1u;
    }
#endif
}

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

BOTW_EXPORT(0x029b95d0, &EnemyKeepAnimeDriven::enter);
BOTW_EXPORT(0x029b96b4, &EnemyKeepAnimeDriven::leave);

} // namespace uking::behavior
