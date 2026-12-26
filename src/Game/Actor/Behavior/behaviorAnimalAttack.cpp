// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAnimalAttack.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct BodyListView {
    BOTW_PAD(0x00, 0x0c);
    be<s32> mCount;
    BOTW_PAD(0x10, 0x04);
    gptr<gptr<void>> mItems;
};
BOTW_CHECK_OFFSET(BodyListView, mCount, 0x0c);
BOTW_CHECK_OFFSET(BodyListView, mItems, 0x14);

struct AttackEntryView {
    BOTW_PAD(0x00, 0x2c);
    be<u32> mVal2c;
};
BOTW_CHECK_OFFSET(AttackEntryView, mVal2c, 0x2c);

struct AttackTableView {
    BOTW_PAD(0x00, 0x240);
    be<u32> mCount;
    gptr<gptr<AttackEntryView>> mEntries;
};
BOTW_CHECK_OFFSET(AttackTableView, mCount, 0x240);
BOTW_CHECK_OFFSET(AttackTableView, mEntries, 0x244);

struct ActorParamSubView {
    BOTW_PAD(0x00, 0x78);
    gptr<AttackTableView> mAttackTable;
};
BOTW_CHECK_OFFSET(ActorParamSubView, mAttackTable, 0x78);

struct AnimalActorView {
    BOTW_PAD(0x00, 0x1f8);
    be<u32> mPos1f8;
    BOTW_PAD(0x1fc, 0x1a0);
    gptr<ActorParamSubView> mParamSub;
    gptr<void> mPhys;
};
BOTW_CHECK_OFFSET(AnimalActorView, mPos1f8, 0x1f8);
BOTW_CHECK_OFFSET(AnimalActorView, mParamSub, 0x39c);
BOTW_CHECK_OFFSET(AnimalActorView, mPhys, 0x3a0);
#endif
} // namespace

void AnimalAttack::enter() {
#if BOTW_GUEST_LAYOUT
    mFlag20 = 0u;
    auto* actor = reinterpret_cast<AnimalActorView*>(static_cast<void*>(mActor));
    botw::abi::call<void>(0x02c19ac4u, actor, &mAttackParam, &actor->mPos1f8);
    if (void* phys = static_cast<void*>(actor->mPhys)) {
        void* key = botw::abi::call<void*>(0x02c19614u);
        if (auto* list = botw::abi::call<BodyListView*>(0x034bcbbcu, phys, key)) {
            if (static_cast<s32>(list->mCount) > 0)
                mBody24 = list->mItems[0];
        }
    }
    if (*mEnableAttack != 0u) {
        botw::abi::call<void>(0x02c1a178u, actor, &mAttackParam, 0u);
        return;
    }
    botw::abi::call<void>(0x029ae038u, this);
    void* atk_mgr = botw::abi::call<void*>(0x02c199c0u, actor);
    auto* table = static_cast<AttackTableView*>(actor->mParamSub->mAttackTable);
    auto* entry = static_cast<u32>(table->mCount) > 8u
                      ? static_cast<AttackEntryView*>(table->mEntries[8])
                      : static_cast<AttackEntryView*>(table->mEntries[0]);
    const f32 scale = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10178a7cu));
    botw::abi::call<void>(0x02c14f90u, atk_mgr, 8192u, 2u, static_cast<u32>(entry->mVal2c), 0u, 0u,
                          scale, 0x1u, 0xffffffffu);
#endif
}

void AnimalAttack::calc() {
#if BOTW_GUEST_LAYOUT
    if (*mEnableAttack == 0)
        return;
    botw::abi::tail_call<void>(0x029ae1f4u, this);
#endif
}

void AnimalAttack::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029ae1bcu, this);
    botw::abi::call<void>(0x02c19c50u, static_cast<void*>(mActor), &mAttackParam);
#endif
}

BOTW_EXPORT(0x029ae070, &AnimalAttack::enter);
BOTW_EXPORT(0x029ae4e0, &AnimalAttack::calc);
BOTW_EXPORT(0x029ae4f4, &AnimalAttack::leave);

} // namespace uking::behavior
