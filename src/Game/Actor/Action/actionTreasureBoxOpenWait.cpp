// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTreasureBoxOpenWait.h"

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

BOTW_EXPORT(0x0242f4a4, &TreasureBoxOpenWait::loadParams_);

BOTW_EXPORT(0x0242f3a8, &TreasureBoxOpenWait::init_);
BOTW_EXPORT(0x0242f49c, &TreasureBoxOpenWait::calc_);
BOTW_EXPORT(0x0242f4a0, &TreasureBoxOpenWait::leave_);
BOTW_EXPORT(0x0242f638, &TreasureBoxOpenWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0242f6f4, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
