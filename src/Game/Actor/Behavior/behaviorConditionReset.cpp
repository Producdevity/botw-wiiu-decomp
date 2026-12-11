// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorConditionReset.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorCondResetView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(ActorCondResetView, mVtable, 0xe8);
#endif
} // namespace

void ConditionReset::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorCondResetView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x10486330u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10486334u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017a038u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
        return;
    if (*mResetBurn != 0u) {
        const u32 fn = static_cast<u32>(actor->mVtable[0x4ac / 4]);
        botw::abi::call<void>(fn, actor, 2u);
    }
    if (*mResetIce != 0u) {
        const u32 fn = static_cast<u32>(actor->mVtable[0x4ac / 4]);
        botw::abi::call<void>(fn, actor, 1u);
    }
    if (*mResetElec != 0u) {
        const u32 fn = static_cast<u32>(actor->mVtable[0x4ac / 4]);
        botw::abi::call<void>(fn, actor, 4u);
    }
#endif
}

void ConditionReset::onChangeChild() { enter(); }

BOTW_EXPORT(0x029b4060, &ConditionReset::enter);
BOTW_EXPORT(0x029b4200, &ConditionReset::onChangeChild);

} // namespace uking::behavior
