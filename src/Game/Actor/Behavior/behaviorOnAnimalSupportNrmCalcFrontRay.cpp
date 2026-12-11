// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorOnAnimalSupportNrmCalcFrontRay.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct SupportCtrlView {
    BOTW_PAD(0x00, 0x24);
    u8 mFlags;
};
BOTW_CHECK_OFFSET(SupportCtrlView, mFlags, 0x24);

struct EnemySupportView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0xb40);
    gptr<SupportCtrlView> mSupportCtrl;
};
BOTW_CHECK_OFFSET(EnemySupportView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(EnemySupportView, mSupportCtrl, 0xc2c);
#endif
} // namespace

void OnAnimalSupportNrmCalcFrontRay::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<EnemySupportView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017e98cu;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0) {
        if (SupportCtrlView* ctrl = actor->mSupportCtrl)
            ctrl->mFlags = static_cast<u8>(ctrl->mFlags | 0x2u);
    }
#endif
}

void OnAnimalSupportNrmCalcFrontRay::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<EnemySupportView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017e98cu;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0) {
        if (SupportCtrlView* ctrl = actor->mSupportCtrl)
            ctrl->mFlags = static_cast<u8>(ctrl->mFlags & ~0x2u);
    }
#endif
}

BOTW_EXPORT(0x029ca61c, &OnAnimalSupportNrmCalcFrontRay::enter);
BOTW_EXPORT(0x029ca6b8, &OnAnimalSupportNrmCalcFrontRay::leave);

} // namespace uking::behavior
