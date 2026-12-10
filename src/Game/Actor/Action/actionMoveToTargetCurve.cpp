// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveToTargetCurve.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool MoveToTargetCurve::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b38u, 0x10489b3cu, 0x1007dfd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487d74u, 0x10487d70u, 0x1007dfc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007dfb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007dfa8u>>(type);
}

bool MoveToTargetCurve::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0214e44cu, this, heap);
}
void MoveToTargetCurve::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0214e454u, this, params);
}
void MoveToTargetCurve::calc_() { botw::abi::tail_call<void>(0x0214e790u, this); }
void MoveToTargetCurve::leave_() { botw::abi::tail_call<void>(0x0214e980u, this); }

void MoveToTargetCurve::loadParams_() {
    botw::abi::call<void>(0x0214e984u, this);
    getMapUnitParam(&mTargetPosition_m, "TargetPosition");
}

BOTW_EXPORT(0x0230035c, &MoveToTargetCurve::loadParams_);
BOTW_EXPORT(0x0230034c, &MoveToTargetCurve::init_);
BOTW_EXPORT(0x02300350, &MoveToTargetCurve::enter_);
BOTW_EXPORT(0x02300354, &MoveToTargetCurve::calc_);
BOTW_EXPORT(0x02300358, &MoveToTargetCurve::leave_);
BOTW_EXPORT(0x023002f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0214e3f8u>);
BOTW_EXPORT(0x023005bc, &MoveToTargetCurve::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0230028c,
            &constructActionWithPad<MoveToTargetCurve, 0x1007e008u, 0x0214e2f4u, 0x3cu>);

} // namespace uking::action
