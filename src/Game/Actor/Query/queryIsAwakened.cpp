// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsAwakened.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorAwakenedView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const void> mVtable;
    BOTW_PAD(0xec, 0xa48);
    be<u32> mAwakenedFlags;
};
BOTW_CHECK_OFFSET(ActorAwakenedView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(ActorAwakenedView, mAwakenedFlags, 0xb34);
#endif
} // namespace

s32 IsAwakened::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(0x104868f4u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104868f8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1019ba2cu;
    }
    auto* actor = reinterpret_cast<ActorAwakenedView*>(static_cast<void*>(mActor));
    if (!actor)
        return 0;
    const u32 fn = *botw::guest_to_host<be<u32>>(actor->mVtable.raw() + 0x0cu);
    if (botw::abi::call<s32>(fn, actor, rtti) == 0)
        return 0;
    return ((static_cast<u32>(actor->mAwakenedFlags) >> 20) & 1u) != 0u ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a92a5c, &IsAwakened::doQuery);

} // namespace uking::query
