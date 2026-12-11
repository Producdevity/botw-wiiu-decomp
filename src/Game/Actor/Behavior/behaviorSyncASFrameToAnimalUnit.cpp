// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSyncASFrameToAnimalUnit.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct AnimalUnitView {
    BOTW_PAD(0x00, 0x08);
    be<u32> mSub;
    BOTW_PAD(0x0c, 0x01);
    u8 mUseDynamic;
    BOTW_PAD(0x0e, 0x1c);
    s8 mSlotIndex;
};
BOTW_CHECK_OFFSET(AnimalUnitView, mSub, 0x08);
BOTW_CHECK_OFFSET(AnimalUnitView, mUseDynamic, 0x0d);
BOTW_CHECK_OFFSET(AnimalUnitView, mSlotIndex, 0x2a);

struct ActorASView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0x2a8);
    gptr<void> mASList;
};
BOTW_CHECK_OFFSET(ActorASView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(ActorASView, mASList, 0x394);
#endif
} // namespace

void SyncASFrameToAnimalUnit::calc() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorASView*>(static_cast<void*>(mActor));
    void* as_list = actor->mASList;
    if (!as_list)
        return;
    const u32 get_unit_fn = static_cast<u32>(actor->mVtable[0x424u / 4u]);
    auto* unit = botw::abi::call<AnimalUnitView*>(get_unit_fn, actor);
    if (!unit)
        return;
    s32 slot = 0;
    if (unit->mUseDynamic == 0u)
        slot = botw::abi::call<s32>(0x032f9420u, &unit->mSub);
    else
        slot = static_cast<s32>(unit->mSlotIndex);
    botw::abi::call<void>(0x0370e494u, as_list, as_list, static_cast<s32>(*mSourceSlot), 0,
                          static_cast<s32>(*mTargetSlot), slot);
#endif
}

BOTW_EXPORT(0x029e1d0c, &SyncASFrameToAnimalUnit::calc);

} // namespace uking::behavior
