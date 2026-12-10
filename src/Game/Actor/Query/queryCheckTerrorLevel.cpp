// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckTerrorLevel.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorTerrorLevelView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const void> mVtable;
    BOTW_PAD(0xec, 0x7fc);
    be<s32> mTerrorLevel;
};
BOTW_CHECK_OFFSET(ActorTerrorLevelView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(ActorTerrorLevelView, mTerrorLevel, 0x8e8);
#endif
} // namespace

s32 CheckTerrorLevel::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(0x104868f4u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104868f8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x101960dcu;
    }
    auto* actor = reinterpret_cast<ActorTerrorLevelView*>(static_cast<void*>(mActor));
    if (!actor)
        return 0;
    const u32 fn = *botw::guest_to_host<be<u32>>(actor->mVtable.raw() + 0x0cu);
    if (botw::abi::call<s32>(fn, actor, rtti) == 0)
        return 0;
    return static_cast<s32>(actor->mTerrorLevel);
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a7b608, &CheckTerrorLevel::doQuery);

} // namespace uking::query
