// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorBattleTensionUp.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorTensionView {
    BOTW_PAD(0x00, 0x364);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(ActorTensionView, mFlags, 0x364);
#endif
} // namespace

void BattleTensionUp::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorTensionView*>(static_cast<const void*>(mActor));
    if ((static_cast<u32>(actor->mFlags) & 0x04000000u) != 0u)
        return;
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x1046378cu);
    if (!mgr)
        return;
    botw::abi::tail_call<void>(0x02a062b0u, botw::guest_to_host<void>(mgr + 0x14u),
                               static_cast<void*>(mActor));
#endif
}

void BattleTensionUp::leave() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x1046378cu);
    if (!mgr)
        return;
    botw::abi::tail_call<void>(0x02a06464u, botw::guest_to_host<void>(mgr + 0x14u),
                               static_cast<void*>(mActor));
#endif
}

BOTW_EXPORT(0x029b045c, &BattleTensionUp::enter);
BOTW_EXPORT(0x029b0484, &BattleTensionUp::leave);

} // namespace uking::behavior
