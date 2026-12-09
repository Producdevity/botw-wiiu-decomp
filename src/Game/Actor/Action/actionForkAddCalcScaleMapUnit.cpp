// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAddCalcScaleMapUnit.h"

namespace uking::action {

bool ForkAddCalcScaleMapUnit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887acu, 0x104887b0u, 0x1004a9e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x1004a9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004a9c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004a9b8u>>(type);
}

bool ForkAddCalcScaleMapUnit::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221d9ecu, this, heap);
}

void ForkAddCalcScaleMapUnit::leave_() { botw::abi::tail_call<void>(0x0221da18u, this); }

void ForkAddCalcScaleMapUnit::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mStartRate_s, "StartRate");
    getStaticParam(&mAddRate_s, "AddRate");
    getStaticParam(&mMinAddScaleRate_s, "MinAddScaleRate");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
}

BOTW_EXPORT(0x021e272c, &ForkAddCalcScaleMapUnit::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021e2058, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x021e20ac, &ForkAddCalcScaleMapUnit::init_);
BOTW_EXPORT(0x021e258c, &ForkAddCalcScaleMapUnit::leave_);
BOTW_EXPORT(0x021e2590, &ForkAddCalcScaleMapUnit::loadParams_);

} // namespace uking::action
