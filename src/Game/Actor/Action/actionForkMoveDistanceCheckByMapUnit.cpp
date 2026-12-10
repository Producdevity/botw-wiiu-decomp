// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkMoveDistanceCheckByMapUnit.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkMoveDistanceCheckByMapUnit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c38u, 0x10488c3cu, 0x10056060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488c28u, 0x10488c2cu, 0x10056050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10056040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10056030u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10056020u>>(type);
}

bool ForkMoveDistanceCheckByMapUnit::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221338cu, this, heap);
}
void ForkMoveDistanceCheckByMapUnit::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02213390u, this, params);
}
void ForkMoveDistanceCheckByMapUnit::calc_() { botw::abi::tail_call<void>(0x022133d8u, this); }
void ForkMoveDistanceCheckByMapUnit::leave_() { botw::abi::tail_call<void>(0x022134ecu, this); }

void ForkMoveDistanceCheckByMapUnit::loadParams_() {
    botw::abi::call<void>(0x022134f0u, this);
    getMapUnitParam(&mRange_m, "Range");
}

BOTW_EXPORT(0x022137fc, &ForkMoveDistanceCheckByMapUnit::loadParams_);
BOTW_EXPORT(0x022137ec, &ForkMoveDistanceCheckByMapUnit::init_);
BOTW_EXPORT(0x022137f0, &ForkMoveDistanceCheckByMapUnit::enter_);
BOTW_EXPORT(0x022137f4, &ForkMoveDistanceCheckByMapUnit::calc_);
BOTW_EXPORT(0x022137f8, &ForkMoveDistanceCheckByMapUnit::leave_);
BOTW_EXPORT(0x02213798, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02213338u>);
BOTW_EXPORT(0x02213930, &ForkMoveDistanceCheckByMapUnit::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x0221372c,
    &constructActionWithPad<ForkMoveDistanceCheckByMapUnit, 0x10056080u, 0x022132bcu, 0x18u>);

} // namespace uking::action
