// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSyncBodyASAndAnimalUnitAS.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct EnemyAnimalUnitView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0xb28);
    gptr<void> mAnimalUnit;
};
BOTW_CHECK_OFFSET(EnemyAnimalUnitView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(EnemyAnimalUnitView, mAnimalUnit, 0xc14);
#endif
} // namespace

void SyncBodyASAndAnimalUnitAS::enter() {
#if BOTW_GUEST_LAYOUT
    mState = -1;
    auto* actor = reinterpret_cast<EnemyAnimalUnitView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10183e10u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0) {
        if (void* unit = actor->mAnimalUnit)
            botw::abi::call<void>(0x02ae05e4u, unit, &mCallback);
    }
#endif
}

void SyncBodyASAndAnimalUnitAS::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<EnemyAnimalUnitView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10183e10u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0) {
        if (void* unit = actor->mAnimalUnit)
            botw::abi::call<void>(0x02ae04a4u, unit, &mCallback);
    }
#endif
}

BOTW_EXPORT(0x029e2470, &SyncBodyASAndAnimalUnitAS::enter);
BOTW_EXPORT(0x029e251c, &SyncBodyASAndAnimalUnitAS::leave);

void SyncBodyASAndAnimalUnitAS::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x029e2234u, &mSyncData, this);
#endif
}

BOTW_EXPORT(0x029e25bc, &SyncBodyASAndAnimalUnitAS::loadParams);

void SyncBodyASAndAnimalUnitAS::destroy(SyncBodyASAndAnimalUnitAS* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    const u32 owner = self->mCallback.mOwner.raw();
    self->mCallback.mVtable = gptr<const void>::from_raw(0x10183de8u);
    if (owner != 0u)
        botw::abi::call<void>(0x02ae04a4u, owner, &self->mCallback);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

BOTW_EXPORT(0x029e23f4, &SyncBodyASAndAnimalUnitAS::destroy);

} // namespace uking::behavior
