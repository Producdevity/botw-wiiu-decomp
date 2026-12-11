// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorHideLifeGage.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct EnemyLifeGageView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0x92c);
    be<u32> mHideLifeGage;
};
BOTW_CHECK_OFFSET(EnemyLifeGageView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(EnemyLifeGageView, mHideLifeGage, 0xa18);
#endif
} // namespace

void HideLifeGage::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<EnemyLifeGageView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017cdb4u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0) {
        mSavedHideFlag = actor->mHideLifeGage;
        actor->mHideLifeGage = 1u;
    }
#endif
}

void HideLifeGage::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<EnemyLifeGageView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017cdb4u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0)
        actor->mHideLifeGage = mSavedHideFlag;
#endif
}

BOTW_EXPORT(0x029c0ed0, &HideLifeGage::enter);
BOTW_EXPORT(0x029c0f70, &HideLifeGage::leave);

} // namespace uking::behavior
