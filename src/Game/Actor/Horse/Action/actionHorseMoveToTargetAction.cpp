// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseMoveToTargetAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HorseMoveToTargetAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdd8u, 0x10492cecu, 0x102a821cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104874b0u, 0x104874bcu, 0x102a820cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a81fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a81ecu>>(type);
}

bool HorseMoveToTargetAction::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032ca8b0u, this, heap);
}
void HorseMoveToTargetAction::calc_() { botw::abi::tail_call<void>(0x032ca9bcu, this); }
void HorseMoveToTargetAction::leave_() { botw::abi::tail_call<void>(0x032cbc00u, this); }

void HorseMoveToTargetAction::loadParams_() {
    botw::abi::call<void>(0x032cbc04u, this);
    getStaticParam(&mIsCancelRequestedPathFirst_s, "IsCancelRequestedPathFirst");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x032ca228, &HorseMoveToTargetAction::loadParams_);
BOTW_EXPORT(0x032ca014, &HorseMoveToTargetAction::init_);
BOTW_EXPORT(0x032ca220, &HorseMoveToTargetAction::calc_);
BOTW_EXPORT(0x032ca224, &HorseMoveToTargetAction::leave_);
BOTW_EXPORT(0x032ca67c, &HorseMoveToTargetAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032ca778, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x032c9fa4,
            &constructActionWithPad<HorseMoveToTargetAction, 0x102a8260u, 0x032ca7ccu, 0x30u>);

} // namespace uking::action
