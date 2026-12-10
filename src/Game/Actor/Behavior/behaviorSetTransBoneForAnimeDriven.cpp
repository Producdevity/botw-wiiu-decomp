// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetTransBoneForAnimeDriven.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorModelAsView {
    BOTW_PAD(0x00, 0x330);
    gptr<void> mModel;
    BOTW_PAD(0x334, 0x60);
    gptr<void> mASList;
};
BOTW_CHECK_OFFSET(ActorModelAsView, mModel, 0x330);
BOTW_CHECK_OFFSET(ActorModelAsView, mASList, 0x394);
#endif
} // namespace

void SetTransBoneForAnimeDriven::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorModelAsView*>(static_cast<const void*>(mActor));
    if (!static_cast<void*>(actor->mModel))
        return;
    void* as_list = static_cast<void*>(actor->mASList);
    if (!as_list)
        return;
    botw::abi::tail_call<void>(0x0370e85cu, as_list, &mBoneName);
#endif
}

void SetTransBoneForAnimeDriven::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorModelAsView*>(static_cast<const void*>(mActor));
    void* as_list = static_cast<void*>(actor->mASList);
    if (!as_list)
        return;
    botw::abi::tail_call<void>(0x0370ea10u, as_list);
#endif
}

BOTW_EXPORT(0x029da214, &SetTransBoneForAnimeDriven::enter);
BOTW_EXPORT(0x029da244, &SetTransBoneForAnimeDriven::leave);

} // namespace uking::behavior
