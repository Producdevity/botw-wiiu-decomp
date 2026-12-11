// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetAnimalSupportNormalCalc.h"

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
struct SupportNormalParam {
    sead::Vector3f mVec00;
    be<f32> mVal0c;
    sead::Vector3f mVec10;
    be<f32> mVal1c;
    u8 mFlag20;
    BOTW_PAD(0x21, 3);
};
BOTW_CHECK_SIZE(SupportNormalParam, 0x24);
#endif
} // namespace

void SetAnimalSupportNormalCalc::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<EnemySupportView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10180514u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
        return;
    SupportCtrlView* ctrl = actor->mSupportCtrl;
    if (!ctrl)
        return;
    botw::GuestLocal<SupportNormalParam> param;
    param->mVec00.x = mParam1c->x;
    param->mVec00.y = mParam1c->y;
    param->mVec00.z = mParam1c->z;
    param->mVal0c = *mParam14;
    param->mVec10.x = mParam20->x;
    param->mVec10.y = mParam20->y;
    param->mVec10.z = mParam20->z;
    param->mVal1c = *mParam18;
    param->mFlag20 = 1u;
    botw::abi::call<void>(0x02b1032cu, ctrl, param.ptr());
    ctrl->mFlags = static_cast<u8>(ctrl->mFlags | 0x1u);
#endif
}

void SetAnimalSupportNormalCalc::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<EnemySupportView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10180514u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0) {
        if (SupportCtrlView* ctrl = actor->mSupportCtrl)
            ctrl->mFlags = static_cast<u8>(ctrl->mFlags & ~0x1u);
    }
#endif
}

BOTW_EXPORT(0x029d3544, &SetAnimalSupportNormalCalc::enter);
BOTW_EXPORT(0x029d3688, &SetAnimalSupportNormalCalc::leave);

} // namespace uking::behavior
