// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckResultOfNPCConflict.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorNpcConflictView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const void> mVtable;
    BOTW_PAD(0xec, 0xa90);
    be<u32> mConflictResult;
};
BOTW_CHECK_OFFSET(ActorNpcConflictView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(ActorNpcConflictView, mConflictResult, 0xb7c);
#endif
} // namespace

s32 CheckResultOfNPCConflict::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(0x104868f4u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104868f8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10194b6cu;
    }
    auto* actor = reinterpret_cast<ActorNpcConflictView*>(static_cast<void*>(mActor));
    if (!actor)
        return 3;
    const u32 fn = *botw::guest_to_host<be<u32>>(actor->mVtable.raw() + 0x0cu);
    if (botw::abi::call<s32>(fn, actor, rtti) == 0)
        return 3;
    const u32 res = static_cast<u32>(actor->mConflictResult);
    return res <= 2u ? static_cast<s32>(res) : 3;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a75e2c, &CheckResultOfNPCConflict::doQuery);

} // namespace uking::query
