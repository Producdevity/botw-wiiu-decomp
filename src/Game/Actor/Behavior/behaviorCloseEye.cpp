// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorCloseEye.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct EnemyEyeView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0x9c0);
    be<u32> mEyeCtrl;
    BOTW_PAD(0xab0, 0x108);
    be<f32> mEyeTimer;
    BOTW_PAD(0xbbc, 0x16);
    u8 mEyeFlag;
};
BOTW_CHECK_OFFSET(EnemyEyeView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(EnemyEyeView, mEyeCtrl, 0xaac);
BOTW_CHECK_OFFSET(EnemyEyeView, mEyeTimer, 0xbb8);
BOTW_CHECK_OFFSET(EnemyEyeView, mEyeFlag, 0xbd2);
#endif
} // namespace

void CloseEye::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<EnemyEyeView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10179f48u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0) {
        botw::abi::call<void>(0x02b27c54u, &actor->mEyeCtrl, &mASName1, &mASName2,
                              static_cast<void*>(mParam24));
        botw::abi::call<void>(0x02b27dccu, &actor->mEyeCtrl);
        botw::abi::call<void>(0x02b291f8u, &actor->mEyeCtrl);
    }
#endif
}

void CloseEye::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<EnemyEyeView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10179f48u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0) {
        const f32 threshold = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10179f58u));
        if (static_cast<f32>(actor->mEyeTimer) > threshold)
            actor->mEyeFlag = 1u;
        else
            botw::abi::call<void>(0x02b27e94u, &actor->mEyeCtrl);
    }
#endif
}

BOTW_EXPORT(0x029b3b70, &CloseEye::enter);
BOTW_EXPORT(0x029b3c24, &CloseEye::leave);

} // namespace uking::behavior
