// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetFrameASPlay.h"

namespace uking::action {

void SetFrameASPlay::loadParams_() {
    getStaticParam(&mTargetIdx_s, "TargetIdx");
    getStaticParam(&mSeqBankIdx_s, "SeqBankIdx");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mASName_s, "ASName");
    getMapUnitParam(&mASFrame_m, "ASFrame");
}

bool SetFrameASPlay::init_(sead::Heap* heap) { return true; }

void SetFrameASPlay::calc_() {}

void SetFrameASPlay::leave_() {}

bool SetFrameASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4d4u, 0x1048a4d8u, 0x1009ae24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009ae14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009ae04u>>(type);
}

BOTW_EXPORT(0x023a44bc, &SetFrameASPlay::loadParams_);

BOTW_EXPORT(0x023a4390, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a43e4, &SetFrameASPlay::init_);
BOTW_EXPORT(0x023a44b4, &SetFrameASPlay::calc_);
BOTW_EXPORT(0x023a44b8, &SetFrameASPlay::leave_);
BOTW_EXPORT(0x023a4670, &SetFrameASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
