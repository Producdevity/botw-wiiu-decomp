// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorForceDispLifeGage.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct EnemyLifeGageDispView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0x920);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(EnemyLifeGageDispView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(EnemyLifeGageDispView, mFlags, 0xa0c);
#endif
} // namespace

void ForceDispLifeGage::enter() {
#if BOTW_GUEST_LAYOUT
    if (*mIsDispOff != 0u)
        return;
    auto* actor = reinterpret_cast<EnemyLifeGageDispView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017c010u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0)
        actor->mFlags = static_cast<u32>(actor->mFlags) | 0x00020000u;
#endif
}

void ForceDispLifeGage::calc() {
#if BOTW_GUEST_LAYOUT
    if (*mIsDispOff == 0u)
        return;
    auto* actor = reinterpret_cast<EnemyLifeGageDispView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017c010u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0) {
        if (botw::abi::call<s32>(0x029bb684u, this) != 0)
            actor->mFlags = static_cast<u32>(actor->mFlags) | 0x00020000u;
        else
            actor->mFlags = static_cast<u32>(actor->mFlags) & ~0x00020000u;
    }
#endif
}

void ForceDispLifeGage::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<EnemyLifeGageDispView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017c010u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0)
        actor->mFlags = static_cast<u32>(actor->mFlags) & ~0x00020000u;
#endif
}

BOTW_EXPORT(0x029bb5e8, &ForceDispLifeGage::enter);
BOTW_EXPORT(0x029bb778, &ForceDispLifeGage::calc);
BOTW_EXPORT(0x029bb850, &ForceDispLifeGage::leave);

} // namespace uking::behavior
