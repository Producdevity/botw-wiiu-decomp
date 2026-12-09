// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackStepToTargetPos.h"

namespace uking::action {

void BackStepToTargetPos::loadParams_() {
    botw::abi::call<void>(0x020fb878u, this); // uking::action::BackStepToTarget::loadParams_
    getStaticParam(&mIsJumpHeightFromHigherPos_s, "IsJumpHeightFromHigherPos");
    getStaticParam(&mStartAS_s, "StartAS");
    getStaticParam(&mLoopAS_s, "LoopAS");
    getStaticParam(&mPreLandAS_s, "PreLandAS");
    getStaticParam(&mEndAS_s, "EndAS");
}

bool BackStepToTargetPos::init_(sead::Heap* heap) { return true; }

bool BackStepToTargetPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487830u, 0x1048782cu, 0x100207e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048780cu, 0x10487810u, 0x100207d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10020798u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10020788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10020778u>>(type);
}

void BackStepToTargetPos::calc_() { botw::abi::tail_call<void>(0x020fbff0u, this); }
void BackStepToTargetPos::leave_() { botw::abi::tail_call<void>(0x020fc170u, this); }

BOTW_EXPORT(0x020fd254, &BackStepToTargetPos::calc_);
BOTW_EXPORT(0x020fd258, &BackStepToTargetPos::leave_);
BOTW_EXPORT(0x020fd25c, &BackStepToTargetPos::loadParams_);

BOTW_EXPORT(0x020fd22c, &BackStepToTargetPos::init_);
BOTW_EXPORT(0x020fd7d8, &BackStepToTargetPos::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
