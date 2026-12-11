// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSiteBossSetFlinchFlag.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct SiteBossActorView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0xe14);
    be<u32> mFlinchFlags;
};
BOTW_CHECK_OFFSET(SiteBossActorView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(SiteBossActorView, mFlinchFlags, 0xf00);
#endif
} // namespace

void SiteBossSetFlinchFlag::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<SiteBossActorView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x10487aa4u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10487aa0u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10182f80u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0)
        actor->mFlinchFlags = static_cast<u32>(actor->mFlinchFlags) | 0x00200000u;
#endif
}

void SiteBossSetFlinchFlag::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<SiteBossActorView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x10487aa4u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10487aa0u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10182f80u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0)
        actor->mFlinchFlags = static_cast<u32>(actor->mFlinchFlags) & ~0x00200000u;
#endif
}

BOTW_EXPORT(0x029dd944, &SiteBossSetFlinchFlag::enter);
BOTW_EXPORT(0x029dd9d4, &SiteBossSetFlinchFlag::leave);

} // namespace uking::behavior
