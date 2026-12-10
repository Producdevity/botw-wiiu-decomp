// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSpeedTerror.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorTerrorMgrView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mTerrorMgr;
};
BOTW_CHECK_OFFSET(ActorTerrorMgrView, mTerrorMgr, 0x388);
#endif
} // namespace

bool SpeedTerror::init_(sead::Heap*) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x03177824u, &mTerrorHandle);
#endif
    return true;
}

void SpeedTerror::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorTerrorMgrView*>(static_cast<const void*>(mActor));
    void* mgr = static_cast<void*>(actor->mTerrorMgr);
    if (!mgr)
        return;
    botw::abi::tail_call<void>(0x03177734u, mgr, &mTerrorHandle);
#endif
}

BOTW_EXPORT(0x029de5d8, &SpeedTerror::init_);
BOTW_EXPORT(0x029de77c, &SpeedTerror::leave);

} // namespace uking::behavior
