// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTreasureBoxOpenWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void TreasureBoxOpenWait::loadParams_() {
    getStaticParam(&mTargetIdx_s, "TargetIdx");
    getStaticParam(&mSeqBankIdx_s, "SeqBankIdx");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mASName_PreOpen_s, "ASName_PreOpen");
    getAITreeVariable(&mIsOpenTreasureBox_a, "IsOpenTreasureBox");
}

bool TreasureBoxOpenWait::init_(sead::Heap* heap) { return true; }

void TreasureBoxOpenWait::calc_() {}

void TreasureBoxOpenWait::leave_() {}

bool TreasureBoxOpenWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad24u, 0x1048ad28u, 0x100b3894u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3884u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b3874u>>(type);
}

void TreasureBoxOpenWait::enter_(ksys::act::ai::InlineParamPack* params) {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsOpenTreasureBox_a), 0x0);
    if (val_1 != 0) {
        detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, params);
        u32 val_2 = detail::readField<u32>(this, 0x1c);
        u8 val_3 = detail::readField<u8>(detail::ptrOf(mIsIgnoreSame_s), 0x0);
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mTargetIdx_s), 0x0);
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mSeqBankIdx_s), 0x0);
        botw::abi::call<void>(0x037946f0u, this, val_2, val_3, val_4, val_5, -1.0f);
        mFlags.set(Flag_Changeable);
        return;
    } else {
        void* ptr_7 = detail::readPtr(this, 0x24);
        const u8 gval_8 = detail::readGlobal<u8>(0x10263a00u);
        u8 val_9 = detail::readField<u8>(ptr_7, 0x0);
        if (static_cast<u32>(val_9) != static_cast<u32>(gval_8)) {
            detail::vcallAt<void>(&mASName_PreOpen_s, 0x4, 0x1c, params);
            u32 val_10 = detail::readField<u32>(this, 0x24);
            u8 val_11 = detail::readField<u8>(detail::ptrOf(mIsIgnoreSame_s), 0x0);
            u32 val_12 = detail::readField<u32>(detail::ptrOf(mTargetIdx_s), 0x0);
            u32 val_13 = detail::readField<u32>(detail::ptrOf(mSeqBankIdx_s), 0x0);
            botw::abi::call<void>(0x037946f0u, this, val_10, val_11, val_12, val_13, -1.0f);
            mFlags.set(Flag_Changeable);
            return;
        } else {
            detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, params);
            u32 val_15 = detail::readField<u32>(this, 0x1c);
            u8 val_16 = detail::readField<u8>(detail::ptrOf(mIsIgnoreSame_s), 0x0);
            u32 val_17 = detail::readField<u32>(detail::ptrOf(mTargetIdx_s), 0x0);
            u32 val_18 = detail::readField<u32>(detail::ptrOf(mSeqBankIdx_s), 0x0);
            botw::abi::call<void>(0x037946f0u, this, val_15, val_16, val_17, val_18, -1.0f);
            mFlags.set(Flag_Changeable);
            return;
        }
    }
}

BOTW_EXPORT(0x0242f3b0, &TreasureBoxOpenWait::enter_);
BOTW_EXPORT(0x0242f4a4, &TreasureBoxOpenWait::loadParams_);

BOTW_EXPORT(0x0242f3a8, &TreasureBoxOpenWait::init_);
BOTW_EXPORT(0x0242f49c, &TreasureBoxOpenWait::calc_);
BOTW_EXPORT(0x0242f4a0, &TreasureBoxOpenWait::leave_);
BOTW_EXPORT(0x0242f638, &TreasureBoxOpenWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0242f6f4, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
