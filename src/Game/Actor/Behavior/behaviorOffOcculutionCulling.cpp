// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorOffOcculutionCulling.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ModelCullView {
    BOTW_PAD(0x00, 0x14);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(ModelCullView, mFlags, 0x14);

struct ActorCullView {
    BOTW_PAD(0x00, 0x3b0);
    gptr<ModelCullView> mModelCtrl;
};
BOTW_CHECK_OFFSET(ActorCullView, mModelCtrl, 0x3b0);
#endif
} // namespace

void OffOcculutionCulling::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorCullView*>(static_cast<const void*>(mActor));
    ModelCullView* ctrl = actor->mModelCtrl;
    if (!ctrl)
        return;
    ctrl->mFlags = static_cast<u32>(ctrl->mFlags) & ~0x02000000u;
#endif
}

void OffOcculutionCulling::calc() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorCullView*>(static_cast<const void*>(mActor));
    ModelCullView* ctrl = actor->mModelCtrl;
    if (!ctrl)
        return;
    ctrl->mFlags = static_cast<u32>(ctrl->mFlags) & ~0x02000000u;
#endif
}

void OffOcculutionCulling::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorCullView*>(static_cast<const void*>(mActor));
    ModelCullView* ctrl = actor->mModelCtrl;
    if (!ctrl)
        return;
    ctrl->mFlags = static_cast<u32>(ctrl->mFlags) | 0x02000000u;
#endif
}

BOTW_EXPORT(0x029ca29c, &OffOcculutionCulling::enter);
BOTW_EXPORT(0x029ca2bc, &OffOcculutionCulling::calc);
BOTW_EXPORT(0x029ca2dc, &OffOcculutionCulling::leave);

} // namespace uking::behavior
