// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSoundStateLoad.h"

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

void SoundStateLoad::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorVtableView*>(static_cast<void*>(mActor));
    if (!actor)
        return;
    auto* guard = botw::guest_to_host<be<u32>>(0x10486c40u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x1048e520u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x101830e0u;
    }
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0)
        botw::abi::call<void>(0x02c097dcu, actor, 0);
#endif
}

BOTW_EXPORT(0x029de088, &SoundStateLoad::enter);

} // namespace uking::behavior
