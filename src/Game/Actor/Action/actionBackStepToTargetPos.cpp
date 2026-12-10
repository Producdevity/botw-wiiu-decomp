// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackStepToTargetPos.h"

#include "Game/Actor/Action/actionCommon.h"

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

void BackStepToTargetPos::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mActor), 0x204);
    detail::writeField<f32>(this, 0xa8, fval_1);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mActor), 0x214);
    detail::writeField<f32>(this, 0xac, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mActor), 0x224);
    detail::writeField<f32>(this, 0xb0, fval_3);
    botw::abi::tail_call<void>(0x020fbb88u, this);
}

BOTW_EXPORT(0x020fd234, &BackStepToTargetPos::enter_);
BOTW_EXPORT(0x020fd254, &BackStepToTargetPos::calc_);
BOTW_EXPORT(0x020fd258, &BackStepToTargetPos::leave_);
BOTW_EXPORT(0x020fd25c, &BackStepToTargetPos::loadParams_);

BOTW_EXPORT(0x020fd22c, &BackStepToTargetPos::init_);
BOTW_EXPORT(0x020fd7d8, &BackStepToTargetPos::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
