// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckEatActor.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct SafeStringRaw {
    gptr<const u8> mStringTop;
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);
#endif
} // namespace

s32 CheckEatActor::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* prev = reinterpret_cast<SafeStringRaw*>(static_cast<void*>(mPrevEatActorName));
    if (!prev)
        return 0;
    auto* actor_name = reinterpret_cast<SafeStringRaw*>(&mActorName);
    const u32 term_a1 = static_cast<u32>(actor_name->mVtable[7]);
    botw::abi::call<void>(term_a1, actor_name);
    const u32 term_a2 = static_cast<u32>(actor_name->mVtable[7]);
    botw::abi::call<void>(term_a2, actor_name);

    const u32 term_p = static_cast<u32>(prev->mVtable[7]);
    const auto lhs_ptr = actor_name->mStringTop;
    botw::abi::call<void>(term_p, prev);

    const auto rhs_ptr = prev->mStringTop;
    if (lhs_ptr.raw() == rhs_ptr.raw())
        return 1;

    const u8* lhs = static_cast<const u8*>(actor_name->mStringTop);
    const u8* rhs = static_cast<const u8*>(prev->mStringTop);
    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 c1 = lhs[i];
        const u8 c2 = rhs[i];
        if (c1 != c2)
            return 0;
        if (c1 == nul)
            return 1;
    }
    return 0;
#else
    return 0;
#endif
}

void CheckEatActor::loadParams() {
    getDynamicParam(&mActorName, "ActorName");
    getAITreeVariable(&mPrevEatActorName, "PrevEatActorName");
}

void CheckEatActor::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "ActorName");
}

BOTW_EXPORT(0x02a55bbc, &CheckEatActor::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a55cd0, void (CheckEatActor::*)(const evfl::QueryArg&),
                     &CheckEatActor::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a55d14, void (CheckEatActor::*)(), &CheckEatActor::loadParams);

} // namespace uking::query
