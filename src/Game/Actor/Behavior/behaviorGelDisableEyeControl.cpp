// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGelDisableEyeControl.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct GelActorView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0xe84);
    be<f32> mEyeTimer;
    BOTW_PAD(0xf74, 0x44);
    u8 mEyeFlags;
};
BOTW_CHECK_OFFSET(GelActorView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(GelActorView, mEyeTimer, 0xf70);
BOTW_CHECK_OFFSET(GelActorView, mEyeFlags, 0xfb8);
#endif
} // namespace

void GelDisableEyeControl::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<GelActorView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x10486b28u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10486b24u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017c45cu;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0) {
        if (*mResetTimer != 0u) {
            const f32 reset_val =
                static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1017c46cu));
            actor->mEyeFlags = static_cast<u8>(actor->mEyeFlags | 0x2u);
            actor->mEyeTimer = reset_val;
        } else {
            actor->mEyeFlags = static_cast<u8>(actor->mEyeFlags | 0x2u);
        }
    }
#endif
}

void GelDisableEyeControl::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<GelActorView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x10486b28u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10486b24u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017c45cu;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0)
        actor->mEyeFlags = static_cast<u8>(actor->mEyeFlags & ~0x2u);
#endif
}

BOTW_EXPORT(0x029bce9c, &GelDisableEyeControl::enter);
BOTW_EXPORT(0x029bcf74, &GelDisableEyeControl::leave);

} // namespace uking::behavior
