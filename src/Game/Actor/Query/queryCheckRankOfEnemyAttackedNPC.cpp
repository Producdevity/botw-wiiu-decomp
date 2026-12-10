// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckRankOfEnemyAttackedNPC.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorNpcRankView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const void> mVtable;
    BOTW_PAD(0xec, 0xa80);
    be<s32> mAttackerRank;
};
BOTW_CHECK_OFFSET(ActorNpcRankView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(ActorNpcRankView, mAttackerRank, 0xb6c);
#endif
} // namespace

s32 CheckRankOfEnemyAttackedNPC::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(0x104868f4u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104868f8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10194850u;
    }
    auto* actor = reinterpret_cast<ActorNpcRankView*>(static_cast<void*>(mActor));
    if (!actor)
        return 0;
    const u32 fn = *botw::guest_to_host<be<u32>>(actor->mVtable.raw() + 0x0cu);
    if (botw::abi::call<s32>(fn, actor, rtti) == 0)
        return 0;
    const s32 rank = static_cast<s32>(actor->mAttackerRank);
    if (rank < 10)
        return 0;
    return rank < 20 ? 1 : 2;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a75388, &CheckRankOfEnemyAttackedNPC::doQuery);

} // namespace uking::query
