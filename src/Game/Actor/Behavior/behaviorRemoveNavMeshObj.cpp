// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorRemoveNavMeshObj.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorNavMeshView {
    BOTW_PAD(0x00, 0x3a0);
    gptr<void> mNavMeshObj;
};
BOTW_CHECK_OFFSET(ActorNavMeshView, mNavMeshObj, 0x3a0);
#endif
} // namespace

void RemoveNavMeshObj::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorNavMeshView*>(static_cast<const void*>(mActor));
    void* obj = static_cast<void*>(actor->mNavMeshObj);
    if (!obj)
        return;
    botw::abi::tail_call<void>(0x034c4118u, obj);
#endif
}

void RemoveNavMeshObj::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorNavMeshView*>(static_cast<const void*>(mActor));
    void* obj = static_cast<void*>(actor->mNavMeshObj);
    if (!obj)
        return;
    botw::abi::tail_call<void>(0x034c4060u, obj, 0);
#endif
}

BOTW_EXPORT(0x029d054c, &RemoveNavMeshObj::enter);
BOTW_EXPORT(0x029d0564, &RemoveNavMeshObj::leave);

} // namespace uking::behavior
