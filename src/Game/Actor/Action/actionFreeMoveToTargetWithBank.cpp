// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreeMoveToTargetWithBank.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void FreeMoveToTargetWithBank::loadParams_() {
    botw::abi::call<void>(0x0222f33cu, this); // uking::action::FreeMoveToTarget::loadParams_
    getStaticParam(&mBankAngleMax_s, "BankAngleMax");
    getStaticParam(&mLimitMoveAngle4Bank_s, "LimitMoveAngle4Bank");
}

bool FreeMoveToTargetWithBank::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ed0u, 0x10488eccu, 0x1005ce1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104882a8u, 0x104882a4u, 0x1005ce0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104882a0u, 0x1048829cu, 0x1005cdfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005cdecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005cddcu>>(type);
}

bool FreeMoveToTargetWithBank::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0222f1f8u, this, heap);
}
void FreeMoveToTargetWithBank::calc_() { botw::abi::tail_call<void>(0x0222f274u, this); }
void FreeMoveToTargetWithBank::leave_() { botw::abi::tail_call<void>(0x0222f338u, this); }

void FreeMoveToTargetWithBank::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0222f1fcu, this);
    detail::writeField<f32>(this, 0x94, 0.0f);
    detail::writeField<f32>(this, 0x98, 0.0f);
    detail::writeField<f32>(this, 0xa0, 0.0f);
}

BOTW_EXPORT(0x02230aac, &FreeMoveToTargetWithBank::enter_);
BOTW_EXPORT(0x02230aa8, &FreeMoveToTargetWithBank::init_);
BOTW_EXPORT(0x02230aec, &FreeMoveToTargetWithBank::calc_);
BOTW_EXPORT(0x02230af0, &FreeMoveToTargetWithBank::leave_);
BOTW_EXPORT(0x02230af4, &FreeMoveToTargetWithBank::loadParams_);

BOTW_EXPORT(0x02230a54, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0222f1a4u>);
BOTW_EXPORT(0x02231538, &FreeMoveToTargetWithBank::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
