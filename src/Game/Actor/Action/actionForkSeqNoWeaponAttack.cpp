// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSeqNoWeaponAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct SeqNoWeaponEntryView {
    BOTW_PAD(0x00, 0x3c);
    be<u32> mParam3c{};
    BOTW_PAD(0x40, 0x0c);
    be<u32> mParam4c{};
};
BOTW_CHECK_OFFSET(SeqNoWeaponEntryView, mParam3c, 0x3c);
BOTW_CHECK_OFFSET(SeqNoWeaponEntryView, mParam4c, 0x4c);

struct SeqNoWeaponTableView {
    BOTW_PAD(0x00, 0x240);
    be<u32> mCount{};
    gptr<gptr<SeqNoWeaponEntryView>> mItems{};
};
BOTW_CHECK_OFFSET(SeqNoWeaponTableView, mCount, 0x240);
BOTW_CHECK_OFFSET(SeqNoWeaponTableView, mItems, 0x244);

struct SeqNoWeaponSub39cView {
    BOTW_PAD(0x00, 0x78);
    gptr<SeqNoWeaponTableView> mTable{};
};
BOTW_CHECK_OFFSET(SeqNoWeaponSub39cView, mTable, 0x78);

struct SeqNoWeaponActorView {
    BOTW_PAD(0x00, 0x39c);
    gptr<SeqNoWeaponSub39cView> mSub39c{};
};
BOTW_CHECK_OFFSET(SeqNoWeaponActorView, mSub39c, 0x39c);

} // namespace

bool ForkSeqNoWeaponAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d84u, 0x10488d88u, 0x1005894cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x1005893cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005892cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005891cu>>(type);
}

bool ForkSeqNoWeaponAttack::init_(sead::Heap* heap) {
    (void)heap;
    botw::abi::call<void>(0x02b55240u, mHelper40);
    mInitFlag = botw::abi::call<u32>(0x021f5fd0u, this);

    const auto* actor = reinterpret_cast<const SeqNoWeaponActorView*>(detail::ptrOf(mActor));
    const auto* table = detail::ptrOf(detail::ptrOf(actor->mSub39c)->mTable);
    const auto* items = detail::ptrOf(table->mItems);
    const auto* entry = detail::ptrOf(static_cast<u32>(table->mCount) > 8u ? items[8] : items[0]);
    mAttackParam = detail::readBool(*detail::ptrOf(mUseAltParam_s))
                       ? static_cast<u32>(entry->mParam4c)
                       : static_cast<u32>(entry->mParam3c);

    for (s32 i = 0; i < 2; ++i) {
        const s32 count = static_cast<s32>(mQueueCount);
        const s32 cap = static_cast<s32>(mQueueCap);
        if (count < cap) {
            s32 idx = static_cast<s32>(mQueueHead) + count;
            mQueueCount = count + 1;
            if (idx >= cap) {
                idx -= cap;
            }
            auto* slot = &detail::ptrOf(mQueueItems)[idx];
            detail::vcallAt<void>(slot, 0x04, 0x14, &mNames[i]);
        }
    }
    return true;
}

void ForkSeqNoWeaponAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021f5eccu, this, params);
}

void ForkSeqNoWeaponAttack::calc_() { botw::abi::tail_call<void>(0x02b55550u, mHelper40); }

void ForkSeqNoWeaponAttack::leave_() { botw::abi::tail_call<void>(0x02b5570cu, mHelper40); }

BOTW_EXPORT(0x0221c660, &ForkSeqNoWeaponAttack::init_);
BOTW_EXPORT(0x0221c7ac, &ForkSeqNoWeaponAttack::calc_);
BOTW_EXPORT(0x0221c7b4, &ForkSeqNoWeaponAttack::leave_);
BOTW_EXPORT(0x0221c7a8, &ForkSeqNoWeaponAttack::enter_);
BOTW_EXPORT(0x0221cc58, &ForkSeqNoWeaponAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
