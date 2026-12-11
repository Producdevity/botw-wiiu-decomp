// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetIsAffectWeak.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorWeakProviderView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(ActorWeakProviderView, mVtable, 0xe8);

struct DamageMgrView {
    BOTW_PAD(0x00, 0x1c);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0x20, 0x16e);
    be<u16> mFlags;
};
BOTW_CHECK_OFFSET(DamageMgrView, mVtable, 0x1c);
BOTW_CHECK_OFFSET(DamageMgrView, mFlags, 0x18e);
#endif
} // namespace

void SetIsAffectWeak::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorWeakProviderView*>(static_cast<void*>(mActor));
    const u32 get_dmg_fn = static_cast<u32>(actor->mVtable[0x3fc / 4]);
    auto* dmg = botw::abi::call<DamageMgrView*>(get_dmg_fn, actor);
    auto* guard = botw::guest_to_host<be<u32>>(0x10486254u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10486510u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10181628u;
    }
    if (!dmg)
        return;
    const u32 check_fn = static_cast<u32>(dmg->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, dmg, rtti) == 0)
        return;
    mPrevValue = static_cast<u8>((static_cast<u16>(dmg->mFlags) >> 3) & 1u);
    const u16 cur = static_cast<u16>(dmg->mFlags);
    if (*mIsAffectWeak != 0u)
        dmg->mFlags = static_cast<u16>(cur | 0x8u);
    else
        dmg->mFlags = static_cast<u16>(cur & ~0x8u);
#endif
}

void SetIsAffectWeak::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorWeakProviderView*>(static_cast<void*>(mActor));
    const u32 get_dmg_fn = static_cast<u32>(actor->mVtable[0x3fc / 4]);
    auto* dmg = botw::abi::call<DamageMgrView*>(get_dmg_fn, actor);
    auto* guard = botw::guest_to_host<be<u32>>(0x10486254u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10486510u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10181628u;
    }
    if (!dmg)
        return;
    const u32 check_fn = static_cast<u32>(dmg->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, dmg, rtti) == 0)
        return;
    const u16 cur = static_cast<u16>(dmg->mFlags);
    if (mPrevValue != 0u)
        dmg->mFlags = static_cast<u16>(cur | 0x8u);
    else
        dmg->mFlags = static_cast<u16>(cur & ~0x8u);
#endif
}

BOTW_EXPORT(0x029d6fbc, &SetIsAffectWeak::enter);
BOTW_EXPORT(0x029d70a8, &SetIsAffectWeak::leave);

} // namespace uking::behavior
