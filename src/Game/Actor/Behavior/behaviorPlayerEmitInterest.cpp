// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorPlayerEmitInterest.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct InterestStateView {
    BOTW_PAD(0x00, 0x48);
    be<u32> mMask;
    be<s32> mLevel;
};
BOTW_CHECK_OFFSET(InterestStateView, mMask, 0x48);
BOTW_CHECK_OFFSET(InterestStateView, mLevel, 0x4c);

struct PlayerInterestActorView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0x29c);
    gptr<InterestStateView> mInterest;
    BOTW_PAD(0x38c, 0x4b4);
    be<u32> mFlags840;
};
BOTW_CHECK_OFFSET(PlayerInterestActorView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(PlayerInterestActorView, mInterest, 0x388);
BOTW_CHECK_OFFSET(PlayerInterestActorView, mFlags840, 0x840);
#endif
} // namespace

void PlayerEmitInterest::calc() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<PlayerInterestActorView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x10486320u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10486324u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017f2a0u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
        return;
    const u32 flags = static_cast<u32>(actor->mFlags840);
    auto* interest = static_cast<InterestStateView*>(actor->mInterest);
    const u32 flag = static_cast<u32>(*mInterestFlag);
    const s32 cur_level = static_cast<s32>(interest->mLevel);
    const s32 new_level =
        (flags & 0x40u) != 0u ? static_cast<s32>(*mQuietLevel) : static_cast<s32>(*mNormalLevel);
    const u32 cur_mask = static_cast<u32>(interest->mMask);
    if (new_level > cur_level)
        interest->mLevel = new_level;
    interest->mMask = cur_mask | flag;
#endif
}

BOTW_EXPORT(0x029ce01c, &PlayerEmitInterest::calc);

} // namespace uking::behavior
