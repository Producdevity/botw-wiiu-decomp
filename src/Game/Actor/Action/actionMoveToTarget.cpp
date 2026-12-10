// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveToTarget.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool MoveToTarget::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104870acu, 0x10489b2cu, 0x1007dcb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104870a8u, 0x104870a4u, 0x1007dca8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007dc98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007dc88u>>(type);
}

bool MoveToTarget::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022ffa60u, this, heap);
}
void MoveToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022ffa68u, this, params);
}
void MoveToTarget::calc_() { botw::abi::tail_call<void>(0x022ffa94u, this); }
void MoveToTarget::leave_() { botw::abi::tail_call<void>(0x022ffba8u, this); }

void MoveToTarget::loadParams_() {
    botw::abi::call<void>(0x022ffbacu, this);
    getMapUnitParam(&mRailMoveSpeed_m, "RailMoveSpeed");
}

BOTW_EXPORT(0x022ff744, &MoveToTarget::loadParams_);
BOTW_EXPORT(0x022ff734, &MoveToTarget::init_);
BOTW_EXPORT(0x022ff738, &MoveToTarget::enter_);
BOTW_EXPORT(0x022ff73c, &MoveToTarget::calc_);
BOTW_EXPORT(0x022ff740, &MoveToTarget::leave_);
BOTW_EXPORT(0x022ff6e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022ffa0cu>);
BOTW_EXPORT(0x022ff878, &MoveToTarget::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022ff674, &constructActionWithPad<MoveToTarget, 0x1007dce0u, 0x022ff980u, 0x14u>);

} // namespace uking::action
