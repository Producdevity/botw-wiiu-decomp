// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorDisableWeakPointActor.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct EnemyPartsView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0xb04);
    be<u32> mPartsHolder;
};
BOTW_CHECK_OFFSET(EnemyPartsView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(EnemyPartsView, mPartsHolder, 0xbf0);
#endif
} // namespace

void DisableWeakPointActor::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<EnemyPartsView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017b16cu;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0) {
        void* link = botw::abi::call<void*>(0x031271f0u, &actor->mPartsHolder, &mPartName);
        if (botw::abi::call<s32>(0x0378da88u, link) != 0)
            botw::abi::call<void>(0x02b38a6cu, &mMsgEnter, link, 1);
    }
#endif
}

void DisableWeakPointActor::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<EnemyPartsView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017b16cu;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0) {
        void* link = botw::abi::call<void*>(0x031271f0u, &actor->mPartsHolder, &mPartName);
        if (botw::abi::call<s32>(0x0378da88u, link) != 0)
            botw::abi::call<void>(0x02b38a6cu, &mMsgLeave, link, 1);
    }
#endif
}

BOTW_EXPORT(0x029b728c, &DisableWeakPointActor::enter);
BOTW_EXPORT(0x029b7348, &DisableWeakPointActor::leave);

} // namespace uking::behavior
