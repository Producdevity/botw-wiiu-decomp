// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorChangeEnemyNoticeUIState.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorVtableView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(ActorVtableView, mVtable, 0xe8);
#endif
} // namespace

void ChangeEnemyNoticeUIState::enter() {
#if BOTW_GUEST_LAYOUT
    s32 state = static_cast<s32>(*mStateParam);
    if (state == 4)
        state = 5;
    const auto* actor = reinterpret_cast<const ActorVtableView*>(static_cast<const void*>(mActor));
    const u32 fn = static_cast<u32>(actor->mVtable[0x2ecu / 4u]);
    botw::abi::call<void>(fn, static_cast<void*>(mActor), state, 0.0f);
#endif
}

BOTW_EXPORT(0x029b3598, &ChangeEnemyNoticeUIState::enter);

} // namespace uking::behavior
