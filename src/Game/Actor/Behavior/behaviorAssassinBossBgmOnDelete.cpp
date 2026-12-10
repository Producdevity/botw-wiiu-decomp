// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAssassinBossBgmOnDelete.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorDeleteStateView {
    BOTW_PAD(0x00, 0x54);
    u8 mState;
    BOTW_PAD(0x55, 0x0f);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(ActorDeleteStateView, mState, 0x54);
BOTW_CHECK_OFFSET(ActorDeleteStateView, mFlags, 0x64);
#endif
} // namespace

void AssassinBossBgmOnDelete::leave() {
#if BOTW_GUEST_LAYOUT
    void* bgm = botw::abi::call<void*>(0x03519c78u);
    if (!bgm)
        return;
    const auto* actor =
        reinterpret_cast<const ActorDeleteStateView*>(static_cast<const void*>(mActor));
    if (actor->mState == 3 || (static_cast<u32>(actor->mFlags) & 1u) != 0u || actor->mState == 2 ||
        (static_cast<u32>(actor->mFlags) & 4u) != 0u) {
        botw::abi::call<void>(0x03510740u, bgm);
    }
#endif
}

BOTW_EXPORT(0x029af780, &AssassinBossBgmOnDelete::leave);

} // namespace uking::behavior
