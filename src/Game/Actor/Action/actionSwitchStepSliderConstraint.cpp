// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwitchStepSliderConstraint.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SwitchStepSliderConstraint::loadParams_() {
    getStaticParam(&mTargetIdx_s, "TargetIdx");
    getStaticParam(&mSeqBankIdx_s, "SeqBankIdx");
    getStaticParam(&mImpulse_s, "Impulse");
    getStaticParam(&mMinLimit_s, "MinLimit");
    getStaticParam(&mMaxLimit_s, "MaxLimit");
    getStaticParam(&mSwTh_s, "SwTh");
    getStaticParam(&mFriction_s, "Friction");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mOnASName_s, "OnASName");
    getStaticParam(&mOffASName_s, "OffASName");
}

bool SwitchStepSliderConstraint::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ab1cu, 0x1048ab20u, 0x100ae6dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ae6ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ae6bcu>>(type);
}

void SwitchStepSliderConstraint::leave_() {
    u32 val_1 = detail::readField<u32>(this, 0x10);
    if (val_1 == 0) {
        return;
    }
    botw::abi::tail_call<void>(0x03458474u, val_1);
}

BOTW_EXPORT(0x02418378, &SwitchStepSliderConstraint::leave_);
BOTW_EXPORT(0x02418388, &SwitchStepSliderConstraint::loadParams_);

BOTW_EXPORT(0x024188b0, &SwitchStepSliderConstraint::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
